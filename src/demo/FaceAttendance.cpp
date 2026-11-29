#include <mup/html.h>

#include <string>

std::string AppShell(std::string currentPage, std::string pageTitle, std::string subtitle, std::string pageContent, std::string currentRole = "Branch Staff");
std::string StatusBadge(std::string label, std::string tone);

// GET demo/attendance/face
std::string FaceAttendance(std::string currentRole) {
    using namespace mup::html;
    const std::string employeeName = currentRole == "Management" ? "Mira Pratama" : currentRole == "Branch Leader" ? "Budi Santoso" : "Rani Amelia";
    const std::string employeeCode = currentRole == "Management" ? "EMP-100" : currentRole == "Branch Leader" ? "EMP-001" : "EMP-018";
    const std::string initials = currentRole == "Management" ? "MP" : currentRole == "Branch Leader" ? "BS" : "RA";
    const std::string branchName = currentRole == "Management" ? "Kantor pusat · Bandung" : "Bandung — Dago";

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"ABSENSI WAJAH · DEMO"},
                h2<(class_ = "page-heading")>{"Check-in dengan wajah"},
                p<(class_ = "page-lead")>{"Verifikasi kehadiran yang cepat, aman, dan terhubung ke cabang."}
            ),
            a<(class_ = "btn secondary", href = "demo/attendance", hx_get = "demo/attendance", hx_target = "#app-shell", hx_swap = "outerHTML")>{"← Kembali"}
        ),
        div_<(class_ = "face-demo-note")>(
            span<>{"◎"},
            div_<>(strong<>{"Simulasi untuk presentasi"}, p<>{"Tidak ada kamera atau pengenalan wajah yang dijalankan. Semua status di halaman ini adalah contoh antarmuka."})
        ),
        div_<(class_ = "grid two face-layout")>(
            section<(class_ = "card face-camera-card")>(
                header<(class_ = "card-head")>(
                    div_<>(h3<>{"Area verifikasi"}, p<(class_ = "muted")>{"Posisikan wajah di dalam bingkai"}),
                    span<(class_ = "spacer")>{},
                    StatusBadge("Siap", "green")
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "camera-stage camera-mock")>(
                        div_<(class_ = "camera-scene")>(
                            div_<(class_ = "scene-glow")>{},
                            div_<(class_ = "scene-avatar")>(
                                span<(class_ = "scene-hair")>{},
                                span<(class_ = "scene-face")>(
                                    span<(class_ = "scene-eye left-eye")>{},
                                    span<(class_ = "scene-eye right-eye")>{},
                                    span<(class_ = "scene-smile")>{}
                                ),
                                span<(class_ = "scene-shirt")>{}
                            ),
                            div_<(class_ = "face-guide")>(
                                span<(class_ = "guide-corner corner-tl")>{},
                                span<(class_ = "guide-corner corner-tr")>{},
                                span<(class_ = "guide-corner corner-bl")>{},
                                span<(class_ = "guide-corner corner-br")>{},
                                span<(class_ = "face-guide-label")>{"POSISIKAN WAJAH"}
                            ),
                            div_<(class_ = "camera-status-pill")>(
                                span<(class_ = "live-pulse")>{},
                                "Kamera simulasi aktif"
                            ),
                            span<(class_ = "camera-time")>{"09:41:08 WIB"}
                        )
                    ),
                    div_<(class_ = "camera-instructions")>(
                        span<(class_ = "instruction-icon")>{"✦"},
                        div_<>(strong<>{"Tips pengambilan absensi"}, small<>{"Pastikan wajah berada di tengah, pencahayaan cukup, dan lepaskan aksesori yang menutupi wajah."})
                    ),
                    div_<(class_ = "camera-bar")>(
                        button<>(
                            (class_ = "btn primary lg", type = "button", hx_post = "demo/attendance/face/check-in", hx_target = "#attendance-feedback", hx_swap = "innerHTML", hx_indicator = "#face-processing"),
                            "◎  Verifikasi & Check-in"
                        ),
                        button<>(
                            (class_ = "btn ghost", type = "button", hx_post = "demo/attendance/face/check-out", hx_target = "#attendance-feedback", hx_swap = "innerHTML", hx_indicator = "#face-processing"),
                            "Check-out"
                        )
                    ),
                    div_<(id = "face-processing", class_ = "loading-inline")>(span<(class_ = "spinner")>{}, "Memverifikasi identitas…")
                )
            ),
            div_<(class_ = "face-details-column")>(
                section<(class_ = "card identity-card")>(
                    header<(class_ = "card-head")>(
                        div_<>(h3<>{"Identitas karyawan"}, p<(class_ = "muted")>{"Profil perangkat yang sedang digunakan"}),
                        span<(class_ = "spacer")>{},
                        StatusBadge("Terverifikasi", "green")
                    ),
                    div_<(class_ = "card-body")>(
                        div_<(class_ = "identity-person")>(
                            span<(class_ = "identity-avatar")>{initials},
                            div_<>(strong<>{employeeName}, small<>{employeeCode + " · " + currentRole})
                        ),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Cabang"}, span<(class_ = "v")>{branchName}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Jadwal kerja"}, span<(class_ = "v")>{"09.00 – 17.00 WIB"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Check-in hari ini"}, span<(class_ = "v")>{"Belum tercatat"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Koordinat demo"}, span<(class_ = "v")>{"−6.8897, 107.6131"})
                    )
                ),
                section<(id = "attendance-feedback", class_ = "card verification-card")>(
                    div_<(class_ = "verification-state success-state")>(
                        span<(class_ = "verification-mark")>{"✓"},
                        h3<>{"Wajah terdeteksi"},
                        p<>{"Pastikan wajah berada di dalam panduan. Verifikasi akan mencatat waktu dan lokasi demonstrasi."},
                        StatusBadge("Siap diverifikasi", "green")
                    )
                ),
                section<(class_ = "card face-states-card")>(
                    header<(class_ = "card-head")>(h3<>{"Contoh status verifikasi"}),
                    div_<(class_ = "card-body state-switches")>(
                        button<>((class_ = "state-choice", type = "button", hx_get = "demo/attendance/face/state/success", hx_target = "#attendance-feedback", hx_swap = "innerHTML"), span<(class_ = "state-icon success-icon")>{"✓"}, span<>(strong<>{"Berhasil"}, small<>{"Tampilkan status check-in sukses"})),
                        button<>((class_ = "state-choice", type = "button", hx_get = "demo/attendance/face/state/processing", hx_target = "#attendance-feedback", hx_swap = "innerHTML"), span<(class_ = "state-icon processing-icon")>{"◌"}, span<>(strong<>{"Memproses"}, small<>{"Tampilkan status verifikasi"})),
                        button<>((class_ = "state-choice", type = "button", hx_get = "demo/attendance/face/state/failure", hx_target = "#attendance-feedback", hx_swap = "innerHTML"), span<(class_ = "state-icon failure-icon")>{"!"}, span<>(strong<>{"Gagal"}, small<>{"Tampilkan instruksi mencoba ulang"}))
                    )
                )
            )
        ),
        div_<(class_ = "location-note")>(
            span<>{"⌖"},
            " Data biometrik dan koordinat aktual tidak dikumpulkan pada demonstrasi ini."
        )
    );

    return AppShell("face", "Absensi Wajah", "Simulasi verifikasi kehadiran karyawan", content, currentRole);
}
