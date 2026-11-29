#include <mup/html.h>

#include <algorithm>
#include <string>
#include <vector>

std::string PresentationGallery(bool shared, std::string selectedProduct, int selectedImage) {
    using namespace mup::html;

    struct Image {
        std::string src;
        std::string kind;
        std::string alt;
    };
    struct Product {
        std::string id;
        std::string name;
        std::string description;
        std::string weight;
        std::string purity;
        std::string price;
        std::vector<Image> images;
    };

    const std::vector<Product> products = {
        {
            "ILE-RNG-024",
            "Cincin Aurora",
            "Cincin emas 18K dengan batu zirconia potong brilliant.",
            "3,82 g",
            "18K · 75%",
            "Rp 2.375.636 / g",
            {
                {"images/cincin-aurora-front.svg", "Foto produk", "Cincin Aurora tampak depan"},
                {"images/cincin-aurora-side.svg", "Detail samping", "Detail batu dan rangka Cincin Aurora"},
                {"images/cincin-aurora-measure.svg", "Ukuran", "Diagram ukuran Cincin Aurora"}
            }
        },
        {
            "ILE-NCK-011",
            "Kalung Senja",
            "Kalung emas 22K dengan liontin motif bunga.",
            "5,14 g",
            "22K · 91,6%",
            "Rp 2.375.636 / g",
            {
                {"images/kalung-senja-front.svg", "Foto produk", "Kalung Senja dan liontin bunga"},
                {"images/kalung-senja-detail.svg", "Detail liontin", "Detail liontin Kalung Senja"},
                {"images/kalung-senja-measure.svg", "Ukuran", "Diagram ukuran Kalung Senja"}
            }
        },
        {
            "ILE-BRC-032",
            "Gelang Purnama",
            "Gelang rantai emas 18K dengan pengunci pengaman.",
            "6,20 g",
            "18K · 75%",
            "Rp 2.375.636 / g",
            {
                {"images/gelang-purnama-front.svg", "Foto produk", "Gelang Purnama tampak depan"},
                {"images/gelang-purnama-clasp.svg", "Detail pengunci", "Detail pengunci Gelang Purnama"},
                {"images/gelang-purnama-measure.svg", "Ukuran", "Diagram ukuran Gelang Purnama"}
            }
        }
    };

    const auto productIt = std::find_if(products.begin(), products.end(), [&](const Product &product) {
        return product.id == selectedProduct;
    });
    const Product &product = productIt == products.end() ? products.front() : *productIt;
    const int imageIndex = product.images.empty()
        ? 0
        : ((selectedImage % static_cast<int>(product.images.size())) + static_cast<int>(product.images.size())) %
              static_cast<int>(product.images.size());
    const Image &image = product.images[imageIndex];
    const std::string galleryBase = shared ? "demo/presentation/shared" : "demo/presentation";

    std::string choices;
    for (const auto &item : products) {
        choices += button<>(
            (
                class_ = std::string("product-choice ") + (item.id == product.id ? "selected" : ""),
                type = "button",
                hx_get = galleryBase + "/product/" + item.id,
                hx_target = "#presentation-gallery",
                hx_swap = "outerHTML",
                aria_pressed = std::string(item.id == product.id ? "true" : "false")
            ),
            img<>((src = item.images.front().src, alt = "")),
            span<>{item.name},
            small<>{item.purity}
        );
    }

    std::string thumbnails;
    std::string indicators;
    for (std::size_t index = 0; index < product.images.size(); ++index) {
        const auto &item = product.images[index];
        const auto imagePath = galleryBase + "/product/" + product.id + "/image?index=" + std::to_string(index);
        thumbnails += a<>(
            (
                class_ = std::string("gallery-thumb ") + (static_cast<int>(index) == imageIndex ? "active" : ""),
                href = imagePath,
                hx_get = imagePath,
                hx_target = "#presentation-gallery",
                hx_swap = "outerHTML",
                aria_label = item.kind
            ),
            img<>((src = item.src, alt = item.alt)),
            span<>{item.kind}
        );
        indicators += a<>(
            (
                class_ = std::string("gallery-dot ") + (static_cast<int>(index) == imageIndex ? "active" : ""),
                href = imagePath,
                hx_get = imagePath,
                hx_target = "#presentation-gallery",
                hx_swap = "outerHTML",
                aria_label = "Gambar " + std::to_string(index + 1)
            ),
            ""
        );
    }

    const int previousIndex = imageIndex == 0 ? static_cast<int>(product.images.size()) - 1 : imageIndex - 1;
    const int nextIndex = (imageIndex + 1) % static_cast<int>(product.images.size());
    const std::string previousPath = galleryBase + "/product/" + product.id + "/image?index=" + std::to_string(previousIndex);
    const std::string nextPath = galleryBase + "/product/" + product.id + "/image?index=" + std::to_string(nextIndex);
    const auto estimatedValue = product.weight;

    return div_<>(
        (id = "presentation-gallery", class_ = std::string("presentation-gallery ") + (shared ? "shared-gallery" : "employee-gallery")),
        div_<(class_ = "presentation-product-selector")>{choices},
        div_<(class_ = "product-presentation-layout")>(
            section<(class_ = "card product-visual-card")>(
                div_<(class_ = "product-image-stage")>(
                    img<>((class_ = "product-main-image", src = image.src, alt = image.alt, loading = "eager")),
                    span<(class_ = "product-image-kind")>{image.kind},
                    a<>((class_ = "gallery-arrow gallery-previous", href = previousPath, hx_get = previousPath, hx_target = "#presentation-gallery", hx_swap = "outerHTML", aria_label = "Gambar sebelumnya"), "‹"),
                    a<>((class_ = "gallery-arrow gallery-next", href = nextPath, hx_get = nextPath, hx_target = "#presentation-gallery", hx_swap = "outerHTML", aria_label = "Gambar berikutnya"), "›")
                ),
                div_<(class_ = "gallery-indicators", aria_label = "Indikator gambar")>{indicators},
                div_<(class_ = "gallery-thumbnails")>{thumbnails}
            ),
            section<(class_ = "card product-detail-card")>(
                header<(class_ = "card-head")>(
                    div_<>(h3<>{shared ? "Informasi produk" : "Detail produk"}, p<(class_ = "muted")>{product.id}),
                    span<(class_ = "spacer")>{},
                    span<(class_ = "badge gold")>{"Katalog demo"}
                ),
                div_<(class_ = "card-body")>(
                    span<(class_ = "eyebrow")>{shared ? "KOLEKSI PILIHAN" : "PRESENTASI PELANGGAN"},
                    h2<(class_ = "product-detail-title")>{product.name},
                    p<(class_ = "product-detail-description")>{product.description},
                    div_<(class_ = "product-characteristics")>(
                        span<(class_ = "product-fact")>{"Kadar " + product.purity},
                        span<(class_ = "product-fact")>{"Berat " + estimatedValue}
                    ),
                    div_<(class_ = "product-live-price")>{product.price},
                    small<(class_ = "muted")>{"Harga jual bahan demo · estimasi akhir mengikuti penilaian produk."},
                    p<(class_ = "shared-price-note")>{shared
                        ? "Foto produk, detail, dan gambar ukuran berasal dari koleksi presentasi yang sama."
                        : "Semua gambar produk termasuk gambar ukuran tersedia melalui slider ini."}
                )
            )
        )
    );
}
