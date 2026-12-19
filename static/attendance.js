"use strict";

(() => {
    const root = document.querySelector(".attendance-page");
    if (!root) return;

    const mode = document.getElementById("attendance-mode")?.value || "checkin";
    const video = document.getElementById("attendance-video");
    const stage = document.querySelector(".attendance-camera-stage");
    const startButton = document.getElementById("camera-start");
    const scanButton = document.getElementById("scan-toggle");
    const stopButton = document.getElementById("camera-stop");
    const cameraStatus = document.getElementById("camera-status-text");
    const cameraError = document.getElementById("attendance-camera-error");
    const result = document.getElementById("attendance-result");
    const resultMark = document.getElementById("attendance-result-mark");
    const resultTitle = document.getElementById("attendance-result-title");
    const resultText = document.getElementById("attendance-result-text");
    const requestState = document.getElementById("attendance-request-state");
    const lastResponse = document.getElementById("attendance-last-response");
    const clock = document.getElementById("attendance-clock");

    let stream = null;
    let scanning = false;
    let requestInFlight = false;
    let scanTimer = 0;
    let requestController = null;
    let attendanceRecorded = false;

    function setResult(state, title, message, mark) {
        result.dataset.result = state;
        resultTitle.textContent = title;
        resultText.textContent = message;
        resultMark.textContent = mark;
    }

    function updateClock() {
        clock.textContent = new Intl.DateTimeFormat("id-ID", {
            hour: "2-digit",
            minute: "2-digit",
            second: "2-digit"
        }).format(new Date());
    }

    function updateScanControls() {
        scanButton.textContent = scanning ? "Jeda pemindaian" : "Lanjutkan pemindaian";
        scanButton.disabled = attendanceRecorded;
        stage.dataset.scanState = attendanceRecorded ? "complete" : scanning ? "scanning" : "paused";
        cameraStatus.textContent = scanning ? "Kamera aktif · memindai" : "Kamera aktif · jeda";
    }

    function scheduleScan(delay) {
        if (!scanning || scanTimer) return;
        scanTimer = window.setTimeout(() => {
            scanTimer = 0;
            void scanNextFrame();
        }, delay);
    }

    function stopScanning() {
        scanning = false;
        if (scanTimer) {
            window.clearTimeout(scanTimer);
            scanTimer = 0;
        }
        if (stream) updateScanControls();
    }

    function startScanning() {
        if (!stream || attendanceRecorded) return;
        scanning = true;
        updateScanControls();
        requestState.textContent = requestInFlight ? "Menunggu respons sebelumnya" : "Siap mengirim";
        scheduleScan(0);
    }

    function frameBlob() {
        if (!video.videoWidth || !video.videoHeight)
            return Promise.reject(new Error("Kamera belum menghasilkan gambar."));

        const maxWidth = 640;
        const scale = Math.min(1, maxWidth / video.videoWidth);
        const canvas = document.createElement("canvas");
        canvas.width = Math.round(video.videoWidth * scale);
        canvas.height = Math.round(video.videoHeight * scale);
        const context = canvas.getContext("2d", { alpha: false });
        if (!context) return Promise.reject(new Error("Tidak dapat menyiapkan frame kamera."));
        context.drawImage(video, 0, 0, canvas.width, canvas.height);

        return new Promise((resolve, reject) => {
            canvas.toBlob(blob => {
                if (blob) resolve(blob);
                else reject(new Error("Tidak dapat mengubah frame kamera."));
            }, "image/jpeg", 0.78);
        });
    }

    async function readResponse(response) {
        const body = await response.text();
        let payload = body;
        if (response.headers.get("content-type")?.includes("application/json")) {
            try {
                payload = JSON.parse(body);
            } catch {
                payload = body;
            }
        }
        if (!response.ok) {
            const reason = typeof payload === "string" ? payload : payload?.message || response.statusText;
            throw new Error(reason || `HTTP ${response.status}`);
        }
        return payload;
    }

    function responseMessage(payload) {
        if (typeof payload === "string")
            return payload.trim() || "Server menerima permintaan tanpa pesan.";
        if (payload && typeof payload === "object") {
            if (typeof payload.message === "string") return payload.message;
            const name = payload.employee_name || payload.name;
            if (typeof name === "string") {
                const confidence = Number.isFinite(payload.confidence)
                    ? ` · kecocokan ${Math.round(payload.confidence * 100)}%`
                    : "";
                return `Wajah terdeteksi: ${name}${confidence}`;
            }
            return JSON.stringify(payload).slice(0, 280);
        }
        return "Respons server diterima.";
    }

    async function scanNextFrame() {
        if (!scanning || !stream) return;
        if (requestInFlight) {
            scheduleScan(250);
            return;
        }

        requestInFlight = true;
        requestState.textContent = "Mengirim frame";
        try {
            const blob = await frameBlob();
            if (!scanning || !stream) return;

            const body = new FormData();
            body.append("face", blob, "attendance-frame.jpg");
            body.append("mode", mode);
            requestController = new AbortController();
            const timeout = window.setTimeout(() => requestController?.abort(), 15000);

            let payload;
            try {
                const response = await fetch("api/face/similarity", {
                    method: "POST",
                    body,
                    credentials: "same-origin",
                    signal: requestController.signal
                });
                payload = await readResponse(response);
            } finally {
                window.clearTimeout(timeout);
                requestController = null;
            }

            lastResponse.textContent = new Intl.DateTimeFormat("id-ID", {
                hour: "2-digit",
                minute: "2-digit",
                second: "2-digit"
            }).format(new Date());
            requestState.textContent = "Respons diterima";

            if (payload && typeof payload === "object" && payload.recorded === true) {
                attendanceRecorded = true;
                scanning = false;
                setResult("success", "Absensi tercatat", responseMessage(payload), "✓");
                requestState.textContent = "Tercatat oleh server";
                updateScanControls();
                startButton.textContent = "Absensi sudah tercatat";
                startButton.disabled = true;
            } else if (payload && typeof payload === "object" && payload.matched === false) {
                setResult("not-matched", "Wajah belum dikenali", responseMessage(payload), "×");
            } else if (payload && typeof payload === "object" && payload.matched === true) {
                setResult("response", "Wajah dikenali", responseMessage(payload), "✓");
            } else {
                setResult("response", "Hasil verifikasi", responseMessage(payload), "…");
            }
        } catch (error) {
            if (error.name !== "AbortError") {
                requestState.textContent = "Request gagal";
                setResult("error", "Verifikasi belum selesai", error.message || "Periksa koneksi lalu coba lagi.", "!");
            }
        } finally {
            requestInFlight = false;
            if (scanning) {
                requestState.textContent = "Menunggu pemindaian berikutnya";
                scheduleScan(1800);
            }
        }
    }

    async function startCamera() {
        if (attendanceRecorded) return;
        cameraError.hidden = true;
        startButton.disabled = true;
        cameraStatus.textContent = "Meminta izin kamera";
        try {
            if (!navigator.mediaDevices?.getUserMedia)
                throw new Error("Kamera membutuhkan HTTPS atau localhost dan browser yang mendukung.");

            stream = await navigator.mediaDevices.getUserMedia({
                audio: false,
                video: {
                    facingMode: "user",
                    width: { ideal: 1280 },
                    height: { ideal: 720 },
                    frameRate: { ideal: 24, max: 30 }
                }
            });
            video.srcObject = stream;
            await video.play();
            stage.dataset.camera = "live";
            startButton.hidden = true;
            scanButton.hidden = false;
            stopButton.hidden = false;
            startScanning();
            setResult("scanning", "Pemindaian berjalan", "Arahkan wajah ke bingkai. Frame dikirim berurutan untuk diverifikasi.", "⌁");
        } catch (error) {
            stream?.getTracks().forEach(track => track.stop());
            stream = null;
            cameraStatus.textContent = "Kamera tidak aktif";
            cameraError.textContent = error.message || "Izin kamera tidak tersedia.";
            cameraError.hidden = false;
            setResult("error", "Kamera belum siap", cameraError.textContent, "!");
        } finally {
            startButton.disabled = false;
        }
    }

    function stopCamera() {
        stopScanning();
        requestController?.abort();
        stream?.getTracks().forEach(track => track.stop());
        stream = null;
        video.srcObject = null;
        stage.dataset.camera = "idle";
        stage.dataset.scanState = "idle";
        cameraStatus.textContent = "Kamera belum aktif";
        startButton.hidden = false;
        startButton.disabled = attendanceRecorded;
        scanButton.hidden = true;
        stopButton.hidden = true;
        requestState.textContent = "Dihentikan";
        if (!attendanceRecorded)
            setResult("waiting", "Menunggu kamera", "Aktifkan kamera untuk mulai verifikasi otomatis.", "…");
    }

    startButton.addEventListener("click", () => void startCamera());
    scanButton.addEventListener("click", () => scanning ? stopScanning() : startScanning());
    stopButton.addEventListener("click", stopCamera);
    updateClock();
    window.setInterval(updateClock, 1000);
})();
