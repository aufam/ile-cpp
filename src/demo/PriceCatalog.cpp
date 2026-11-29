#include <mup/html.h>

#include <string>

std::string AppShell(
    std::string currentPage,
    std::string pageTitle,
    std::string subtitle,
    std::string pageContent,
    std::string currentRole = "Branch Staff"
);
std::string PriceTable(std::string branchId, bool editable, std::string currentRole, std::string category);

// GET demo/prices?branchId=BDG-DAGO&category=gold
std::string PriceCatalog(std::string currentRole, std::string branchId, std::string category) {
    using namespace mup::html;
    if (currentRole != "Management" || branchId.empty())
        branchId = "BDG-DAGO";
    if (category.empty())
        category = "gold";

    const std::string branchName    = branchId == "BDG-BUAHBATU"    ? "Bandung — Buah Batu"
                                      : branchId == "BDG-ANTAPANI"  ? "Bandung — Antapani"
                                      : branchId == "BDG-CIMAHI"    ? "Cimahi"
                                      : currentRole == "Management" ? "Bandung — Dago (dipilih)"
                                                                    : "Bandung — Dago";
    const std::string priceCategory = category == "sell"    ? "Harga Kami Jual"
                                      : category == "other" ? "Harga Kami Beli · Logam Mulia Lain"
                                                            : "Harga Kami Beli · Emas";

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"KATALOG HARGA · DEMO"},
                h2<(class_ = "page-heading")>{"Harga produk"},
                p<(class_ = "page-lead")>{"Harga referensi demo per cabang. Bukan harga pasar langsung."}
            ),
            div_<(class_ = "price-toolbar-actions")>(
                form<>(
                    (class_     = "field role-management-only",
                     hx_get     = "demo/prices",
                     hx_target  = "#app-shell",
                     hx_swap    = "outerHTML",
                     hx_trigger = "change"),
                    label<(for_ = "price-catalog-branch-select")>{"Bandingkan katalog"},
                    select_<(id = "price-catalog-branch-select", class_ = "select", name_ = "branchId")>(
                        option<>((value = "BDG-DAGO", selected = branchId == "BDG-DAGO"), "Bandung — Dago"),
                        option<>((value = "BDG-BUAHBATU", selected = branchId == "BDG-BUAHBATU"), "Bandung — Buah Batu"),
                        option<>((value = "BDG-ANTAPANI", selected = branchId == "BDG-ANTAPANI"), "Bandung — Antapani"),
                        option<>((value = "BDG-CIMAHI", selected = branchId == "BDG-CIMAHI"), "Cimahi")
                    )
                ),
                span<(id = "price-branch-label", class_ = "pill live")>{branchName},
                button<>(
                    (class_    = "btn secondary role-price-editor",
                     type      = "button",
                     hx_get    = "demo/prices/manage",
                     hx_target = "#app-shell",
                     hx_swap   = "outerHTML"),
                    "⚙ Kelola harga"
                )
            )
        ),
        div_<(class_ = "sync-hero price-disclaimer")>(
            span<(class_ = "sync-symbol")>{"ⓘ"},
            div_<>(
                strong<>{"Harga awal dari katalog referensi"},
                p<>{"Nilai di bawah adalah mock/demo IDR yang dapat berbeda per cabang. Perubahan demo tersimpan di browser ini."}
            )
        ),
        div_<(class_ = "price-category-tabs")>(
            a<>((class_    = std::string("price-category-tab ") + (category == "gold" ? "active" : ""),
                 href      = "demo/prices?branchId=" + branchId + "&category=gold",
                 hx_get    = "demo/prices?branchId=" + branchId + "&category=gold",
                 hx_target = "#app-shell",
                 hx_swap   = "outerHTML"),
                "Harga Kami Beli · Emas"),
            a<>((class_    = std::string("price-category-tab ") + (category == "other" ? "active" : ""),
                 href      = "demo/prices?branchId=" + branchId + "&category=other",
                 hx_get    = "demo/prices?branchId=" + branchId + "&category=other",
                 hx_target = "#app-shell",
                 hx_swap   = "outerHTML"),
                "Harga Kami Beli · Logam Lain"),
            a<>((class_    = std::string("price-category-tab ") + (category == "sell" ? "active" : ""),
                 href      = "demo/prices?branchId=" + branchId + "&category=sell",
                 hx_get    = "demo/prices?branchId=" + branchId + "&category=sell",
                 hx_target = "#app-shell",
                 hx_swap   = "outerHTML"),
                "Harga Kami Jual")
        ),
        section<(class_ = "card price-catalog-card")>(
            header<(class_ = "card-head")>(
                div_<>(
                    h3<(id = "price-category-title")>{priceCategory},
                    p<(class_ = "muted")>{"Harga beli referensi, dipilah berdasarkan kategori produk."}
                ),
                span<(class_ = "spacer")>{},
                span<(class_ = "price-updated-note")>{"Katalog demo"}
            ),
            div_<(id = "price-catalog-body")>{PriceTable(branchId, false, currentRole, category)},
            div_<(class_ = "price-catalog-note")>(
                "Kondisi fisik emas batangan memengaruhi harga pembelian. Harga setiap cabang dapat dikelola secara terpisah."
            )
        ),
        section<(id = "branch-price-comparison", class_ = "card branch-price-comparison role-management-only")>(
            header<(class_ = "card-head")>(div_<>(
                h3<>{"Perbandingan antar cabang"},
                p<(class_ = "muted")>{"Tersedia untuk Management · harga katalog referensi per cabang"}
            )),
            div_<(id = "price-comparison-body", class_ = "table-wrap")>(table<(class_ = "tbl")>(
                thead<>(tr<>(th<>{"Cabang"}, th<>{"Gold Material / g"}, th<>{"Perhiasan K18 / g"}, th<>{"Mode"})),
                tbody<>(
                    tr<>(td<>{"Bandung — Dago"}, td<>{"Rp 2.375.636"}, td<>{"Rp 1.525.835"}, td<>{"Katalog demo"}),
                    tr<>(td<>{"Bandung — Buah Batu"}, td<>{"Rp 2.375.636"}, td<>{"Rp 1.525.835"}, td<>{"Konfigurasi cabang"}),
                    tr<>(td<>{"Bandung — Antapani"}, td<>{"Rp 2.375.636"}, td<>{"Rp 1.525.835"}, td<>{"Konfigurasi cabang"}),
                    tr<>(td<>{"Cimahi"}, td<>{"Rp 2.375.636"}, td<>{"Rp 1.525.835"}, td<>{"Konfigurasi cabang"})
                )
            ))
        )
    );

    return AppShell("prices", "Harga Produk", "Katalog harga demo dan konfigurasi per cabang", content, currentRole);
}
