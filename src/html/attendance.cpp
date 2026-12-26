module;

#include <string>
#include <string_view>

#include <mup/html.h>

module ile;
using namespace mup::html;

static auto escape_attendance_html(std::string_view value) -> std::string {
    std::string escaped;
    escaped.reserve(value.size());
    for (const char character : value) {
        switch (character) {
        case '&': escaped += "&amp;"; break;
        case '<': escaped += "&lt;"; break;
        case '>': escaped += "&gt;"; break;
        case '"': escaped += "&quot;"; break;
        case '\'': escaped += "&#39;"; break;
        default: escaped += character; break;
        }
    }
    return escaped;
}

static auto employee_initials(std::string_view name) -> std::string {
    const auto first = name.find_first_not_of(' ');
    if (first == std::string_view::npos)
        return "?";

    const auto last      = name.find_last_not_of(' ');
    const auto separator = name.find(' ', first);
    if (separator == std::string_view::npos || separator > last)
        return std::string(name.substr(first, 1));

    return std::string(name.substr(first, 1)) + std::string(name.substr(last, 1));
}

auto ile::html::Attendance(const Employee &employee, const Branch &branch, std::string_view mode) -> std::string {
    const bool is_checkout = mode == "checkout";
    const auto mode_name   = is_checkout ? "Check-out" : "Check-in";
    const auto mode_query  = is_checkout ? "checkout" : "checkin";
    const auto today_state = is_checkout ? "Check-in tercatat · 08.54" : "Belum tercatat";

    const std::string mode_tabs = nav<(class_ = "attendance-mode-switch", aria_label = "Pilih jenis absensi")>(
        a<>(class_       = "attendance-mode-tab" + std::string(is_checkout ? "" : " active"),
            href         = "attendance?mode=checkin",
            aria_current = is_checkout ? "false" : "page",
            span<(class_ = "mode-tab-icon")>{"↘"},
            span<>(strong<>{"Check-in"}, small<>{"Mulai hari kerja"})),
        a<>(class_       = "attendance-mode-tab" + std::string(is_checkout ? " active" : ""),
            href         = "attendance?mode=checkout",
            aria_current = is_checkout ? "page" : "false",
            span<(class_ = "mode-tab-icon")>{"↗"},
            span<>(strong<>{"Check-out"}, small<>{"Akhiri hari kerja"}))
    );

    const auto camera_scene = div_<(class_ = "camera-scene", aria_hidden = "true")>(
        div_<(class_ = "scene-glow")>{},
        div_<(class_ = "scene-avatar")>(
            div_<(class_ = "scene-hair")>{},
            div_<(class_ = "scene-face")>(
                span<(class_ = "scene-eye left-eye")>{},
                span<(class_ = "scene-eye right-eye")>{},
                span<(class_ = "scene-smile")>{}
            ),
            div_<(class_ = "scene-shirt")>{}
        )
    );

    const auto face_guide = div_<(class_ = "face-guide", aria_hidden = "true")>(
        span<(class_ = "guide-corner corner-tl")>{},
        span<(class_ = "guide-corner corner-tr")>{},
        span<(class_ = "guide-corner corner-bl")>{},
        span<(class_ = "guide-corner corner-br")>{},
        span<(class_ = "face-guide-label")>{"POSISIKAN WAJAH DI DALAM BINGKAI"}
    );

    const auto camera_stage = div_<>(
        class_ = "camera-stage attendance-camera-stage",
        mup::RuntimeAttr{"data-camera=\"idle\""},
        mup::RuntimeAttr{"data-scan-state=\"idle\""},
        video<(id = "attendance-video", class_ = "attendance-video", autoplay, muted, playsinline)>{},
        camera_scene,
        div_<(class_ = "camera-status-pill")>(
            span<(id = "camera-live-dot", class_ = "camera-live-dot")>{}, span<(id = "camera-status-text")>{"Kamera belum aktif"}
        ),
        face_guide,
        div_<(class_ = "attendance-scan-beam", aria_hidden = "true")>{},
        time_<(id = "attendance-clock", class_ = "camera-time")>{"--:--:--"}
    );

    const auto camera_controls = div_<(class_ = "attendance-camera-controls")>(
        button<(id = "camera-start", class_ = "btn primary", type = "button")>{"Aktifkan kamera & mulai"},
        button<(id = "scan-toggle", class_ = "btn secondary", type = "button", hidden)>{"Jeda pemindaian"},
        button<(id = "camera-stop", class_ = "btn ghost", type = "button", hidden)>{"Matikan kamera"}
    );

    const auto camera_error = p<(id = "attendance-camera-error", class_ = "attendance-camera-error", role = "alert", hidden)>{};

    const auto camera_card = section<(class_ = "card pad attendance-camera-card")>(
        div_<(class_ = "attendance-card-heading")>(
            div_<>(
                span<(class_ = "eyebrow")>{"VERIFIKASI LANGSUNG"},
                h3<>{"Pengenalan wajah"},
                p<>{"Arahkan wajah ke kamera dan tetap di dalam bingkai."}
            ),
            span<(class_ = "badge gray")>(span<(class_ = "dot")>{}, "Live")
        ),
        camera_stage,
        div_<(class_ = "camera-instructions")>(
            span<(class_ = "instruction-icon")>{"✦"},
            span<>(
                strong<>{"Pencahayaan cukup, wajah terlihat jelas"},
                small<>{"Pemindaian mengirim satu frame per permintaan. Permintaan berikutnya menunggu sampai respons sebelumnya "
                        "selesai."}
            )
        ),
        camera_controls,
        camera_error
    );

    const auto identity_card = section<(class_ = "card pad identity-card attendance-identity-card")>(
        span<(class_ = "eyebrow")>{"AKUN AKTIF"},
        div_<(class_ = "identity-person")>(
            span<(class_ = "identity-avatar")>{employee_initials(employee.name)},
            span<>(
                strong<>{escape_attendance_html(employee.name)},
                small<>{escape_attendance_html(branch.name.empty() ? "Kantor pusat" : branch.name)}
            ),
            span<(class_ = "badge blue")>{"Sesi masuk"}
        )
    );

    const auto today_card = section<(class_ = "card pad attendance-day-card")>(
        div_<(class_ = "attendance-card-heading")>(
            div_<>(span<(class_ = "eyebrow")>{"RINGKASAN HARI INI"}, h3<>{mode_name}), span<(class_ = "badge amber")>{"DEMO"}
        ),
        div_<(class_ = "attendance-day-status")>(
            span<(class_ = "attendance-day-icon")>{is_checkout ? "↗" : "◷"},
            span<>(
                strong<>{today_state},
                small<>{
                    is_checkout ? "Contoh check-in tersimpan untuk simulasi."
                                : "Status akan diperbarui setelah server mengonfirmasi absensi."
                }
            )
        ),
        div_<(class_ = "attendance-shift-row")>(span<>{"Jadwal contoh"}, strong<>{"09.00–18.00"})
    );

    const auto result_card = section<(class_ = "card pad attendance-result-card")>(
        span<(class_ = "eyebrow")>{"HASIL PEMINDAIAN"},
        div_<>(
            id        = "attendance-result",
            class_    = "verification-state",
            aria_live = "polite",
            mup::RuntimeAttr{"data-result=\"waiting\""},
            div_<(id = "attendance-result-mark", class_ = "verification-mark")>{"…"},
            h3<(id = "attendance-result-title")>{"Menunggu kamera"},
            p<(id = "attendance-result-text")>{"Aktifkan kamera untuk mulai verifikasi otomatis."}
        ),
        div_<(class_ = "attendance-request-meta")>(
            span<>{"Status request"}, strong<(id = "attendance-request-state")>{"Belum dimulai"}
        ),
        div_<(class_ = "attendance-request-meta")>(span<>{"Respons terakhir"}, strong<(id = "attendance-last-response")>{"—"})
    );

    const auto privacy_note = aside<(class_ = "face-demo-note attendance-privacy-note")>(
        span<>{"◉"},
        div_<>(
            strong<>{"Kamera aktif hanya setelah Anda mengizinkan akses"},
            p<>{"Frame dikirim ke layanan verifikasi selama pemindaian. Cara server memproses atau menyimpan data wajah "
                "ditentukan oleh kebijakan backend."}
        )
    );

    std::string content = div_<>(
        class_ = "attendance-page",
        div_<(class_ = "page-title-row attendance-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"ABSENSI HARI INI"},
                h2<(class_ = "page-heading")>{"Verifikasi wajah"},
                p<(class_ = "page-lead")>{"Check-in dan check-out dengan pemindaian kamera langsung."}
            ),
            span<(class_ = "badge blue attendance-mode-badge")>(span<(class_ = "dot")>{}, mode_name)
        ),
        mode_tabs,
        privacy_note,
        div_<(class_ = "grid face-layout attendance-layout")>(
            camera_card, div_<(class_ = "face-details-column")>(identity_card, today_card, result_card)
        ),
        input<>(type = "hidden", id = "attendance-mode", value = mode_query),
        script<(src = "attendance.js", defer)>{}
    );

    return App(Page::Attendance, employee, branch, std::move(content));
}
