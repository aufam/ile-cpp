#include <mup/html.h>

// POST demo/recording/state — response fragment for recording lifecycle controls.
std::string RecordingControls(std::string state, int elapsedSeconds, std::string recentTranscript) {
    using namespace mup::html;
    const std::string stateClass = state == "recording" ? "recording" : state == "paused" ? "paused" : "stopped";
    const int safeSeconds = elapsedSeconds < 0 ? 0 : elapsedSeconds;
    const std::string duration =
        std::string(safeSeconds / 60 < 10 ? "0" : "") + std::to_string(safeSeconds / 60) + ":" +
        std::string(safeSeconds % 60 < 10 ? "0" : "") + std::to_string(safeSeconds % 60);
    const mup::RuntimeAttr pollRequest{
        state == "recording" ? "hx-post=\"demo/recording/tick\"" : ""
    };
    const mup::RuntimeAttr pollTrigger{
        state == "recording" ? "hx-trigger=\"every 5s\"" : ""
    };

    return div_<>(
        (id = "recording-float",
         class_ = "rec-float",
         aria_label = "Kontrol rekaman presentasi",
         hx_target = "#recording-float",
         hx_swap = "outerHTML",
         pollRequest,
         pollTrigger),
        div_<(class_ = "rec-float-head")>(
            span<>((id = "recording-indicator", class_ = std::string("rec-dot ") + stateClass), ""),
            span<(class_ = "rec-float-title")>{"Catatan presentasi"},
            span<(id = "recording-time", class_ = "rec-float-time")>{duration}
        ),
        div_<(id = "live-transcription", class_ = "rec-float-transcript", aria_live = "polite")>(
            div_<(class_ = "seg interim")>(
                span<(class_ = "when")>{"LIVE TRANSKRIPSI"},
                recentTranscript.empty() ? "Transkrip live menunggu rekaman." : recentTranscript
            )
        ),
        div_<(class_ = "rec-float-controls")>(
            form<>(
                (hx_post = "demo/recording/state", hx_target = "#recording-float", hx_swap = "outerHTML"),
                input<>((type = "hidden", name_ = "status", value = std::string(state == "recording" ? "paused" : "recording"))),
                button<>((class_ = std::string("rec-ctl ") + (state == "recording" ? "rec" : ""), type = "submit", aria_label = std::string(state == "recording" ? "Jeda rekaman" : "Mulai atau lanjutkan rekaman")), state == "recording" ? "Ⅱ" : "●")
            ),
            form<>(
                (hx_post = "demo/recording/state", hx_target = "#recording-float", hx_swap = "outerHTML"),
                input<(type = "hidden", name_ = "status", value = "paused")>,
                button<>(
                    (class_ = "rec-ctl ghost", type = "submit", aria_label = "Jeda rekaman", disabled_ = state != "recording"),
                    "Ⅱ"
                )
            ),
            form<>(
                (hx_post = "demo/recording/state", hx_target = "#recording-float", hx_swap = "outerHTML"),
                input<(type = "hidden", name_ = "status", value = "stopped")>,
                button<(class_ = "rec-ctl ghost", type = "submit", aria_label = "Hentikan rekaman")>{"■"}
            )
        ),
        p<(class_ = "recording-disclaimer")>{"HTMX demo · tidak merekam audio atau mengenali suara."}
    );
}
