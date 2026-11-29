#include <mup/html.h>

#include <string>

std::string PresentationGallery(bool shared, std::string productId, int imageIndex);

// GET demo/presentation/shared?token=ile-dago-demo
std::string SharedPresentation() {
    using namespace mup::html;

    return div_<(id = "shared-presentation-root", class_ = "public-page")>(
        div_<(class_ = "public-wrap shared-presentation-wrap")>(
            header<(class_ = "public-head")>(
                img<(src = "favicon.png", alt = "ILE")>,
                b<>{"I LOVE EMAS"}
            ),
            div_<(class_ = "public-share-intro")>(
                span<(class_ = "eyebrow")>{"KATALOG PILIHAN"},
                h1<(class_ = "display")>{"Koleksi pilihan ILE"},
                p<>{"Tampilan bersama untuk pelanggan · Bandung — Dago"}
            ),
            div_<(class_ = "public-demo-disclaimer")>{"Tautan demo publik · tidak memerlukan akun · harga contoh"},
            PresentationGallery(true, "ILE-RNG-024", 0),
            footer<(class_ = "public-footnote")>{"Dibagikan dengan aman oleh ILE · Semua gambar termasuk foto ukuran berasal dari katalog produk yang sama."}
        )
    );
}
