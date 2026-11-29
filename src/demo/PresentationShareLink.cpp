#include <mup/html.h>

#include <string>

// GET demo/presentation/share
std::string PresentationShareLink(std::string shareToken) {
    using namespace mup::html;

    const std::string relativeUrl = "demo/presentation/shared?token=" + shareToken;
    return div_<(id = "presentation-share-status", class_ = "presentation-share-card")>(
        div_<>(
            span<(class_ = "eyebrow")>{"LINK PELANGGAN"},
            h3<>{"Koleksi ILE siap dibagikan"},
            p<>{"Tautan relatif ini membuka halaman publik dengan foto, detail ukuran, dan informasi produk yang sama."}
        ),
        code<>{relativeUrl},
        a<>(
            (class_ = "btn secondary sm", href = relativeUrl, hx_get = relativeUrl, hx_target = "body", hx_swap = "innerHTML"),
            "Buka pratinjau pelanggan →"
        )
    );
}
