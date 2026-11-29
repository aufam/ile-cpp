#include <mup/html.h>

#include <string>

std::string AppShell(std::string currentPage, std::string pageTitle, std::string subtitle, std::string pageContent, std::string currentRole = "Branch Staff");
std::string PresentationGallery(bool shared, std::string productId, int imageIndex);
std::string RecordingControls(std::string state, int elapsedSeconds, std::string recentTranscript);

// GET demo/presentation
std::string ProductPresentation(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<(class_ = "role-presenter-only")>(
        div_<(class_ = "page-title-row presentation-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"PRESENTASI PELANGGAN"},
                h2<(class_ = "page-heading")>{"Pilihan istimewa untuk Anda"},
                p<(class_ = "page-lead")>{"Jelajahi detail perhiasan, ukuran, dan harga cabang bersama konsultan ILE."}
            ),
            div_<(class_ = "action-row")>(
                button<>(
                    (class_ = "btn secondary", type = "button", hx_get = "demo/presentation/share", hx_target = "#presentation-share-status", hx_swap = "innerHTML"),
                    "▦ Bagikan tautan"
                ),
                a<(class_ = "btn ghost", href = "demo/presentation/shared?token=ile-dago-demo", hx_get = "demo/presentation/shared?token=ile-dago-demo", hx_target = "body", hx_swap = "innerHTML")>{"Pratinjau pelanggan ↗"}
            )
        ),
        div_<(class_ = "presentation-demo-note")>(
            span<>{"✦"},
            " Presentasi produk tersedia untuk Branch Staff dan Branch Leader. Gambar ukuran disertakan bersama foto produk."
        ),
        div_<(id = "presentation-share-status", class_ = "presentation-share-status", aria_live = "polite")>{},
        PresentationGallery(false, "ILE-RNG-024", 0),
        div_<(class_ = "presentation-footnote")>(
            span<(class_ = "live-pulse")>{},
            "Harga mengikuti konfigurasi cabang aktif · semua nilai merupakan data katalog demo."
        ),
        RecordingControls("stopped", 0, "")
    );

    return AppShell("presentation", "Presentasi Produk", "Mode pelanggan untuk Branch Staff dan Branch Leader", content, currentRole);
}
