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

// GET demo/prices/manage
std::string PriceManagement(std::string currentRole, std::string branchId, std::string category) {
    using namespace mup::html;
    if (currentRole == "Branch Staff" || branchId.empty())
        branchId = "BDG-DAGO";
    if (currentRole == "Branch Leader")
        branchId = "BDG-DAGO";
    if (category.empty())
        category = "all";

    auto content = div_<>(
        a<(class_ = "back-link", href = "?view=prices", hx_get = "demo/prices", hx_target = "#app-shell", hx_swap = "outerHTML")>{
            "← Kembali ke katalog"
        },
        div_<(class_ = "page-title-row price-manage-heading")>(
            div_<>(
                span<(class_ = "eyebrow")>{"PENGELOLAAN HARGA · DEMO"},
                h2<(class_ = "page-heading")>{"Kelola harga cabang"},
                p<(class_ = "page-lead")>{"Perubahan harga tersimpan pada mock store lokal dan memiliki jejak pembaruan."}
            ),
            span<(id = "price-editor-branch", class_ = "pill live")>{
                branchId == "BDG-BUAHBATU"   ? "Bandung — Buah Batu"
                : branchId == "BDG-ANTAPANI" ? "Bandung — Antapani"
                : branchId == "BDG-CIMAHI"   ? "Cimahi"
                                             : "Bandung — Dago"
            }
        ),
        div_<(class_ = "role-permission-note")>(
            span<>{"⌑"},
            p<>{"Branch Leader hanya dapat mengubah harga di cabangnya sendiri. Management dapat memilih cabang mana pun dan "
                "membandingkan katalog."}
        ),
        form<>(
            (class_     = "price-manage-toolbar",
             hx_get     = "demo/prices/manage",
             hx_target  = "#app-shell",
             hx_swap    = "outerHTML",
             hx_trigger = "change"),
            div_<(class_ = "field role-management-only")>(
                label<(for_ = "price-branch-select")>{"Cabang harga"},
                select_<>(
                    (id = "price-branch-select", class_ = "select", name_ = "branchId", disabled_ = currentRole != "Management"),
                    option<>((value = "BDG-DAGO", selected = branchId == "BDG-DAGO"), "Bandung — Dago"),
                    option<>((value = "BDG-BUAHBATU", selected = branchId == "BDG-BUAHBATU"), "Bandung — Buah Batu"),
                    option<>((value = "BDG-ANTAPANI", selected = branchId == "BDG-ANTAPANI"), "Bandung — Antapani"),
                    option<>((value = "BDG-CIMAHI", selected = branchId == "BDG-CIMAHI"), "Cimahi")
                )
            ),
            div_<(class_ = "field")>(
                label<(for_ = "price-category-select")>{"Kategori"},
                select_<>(
                    (id = "price-category-select", class_ = "select", name_ = "category"),
                    option<>((value = "all", selected = category == "all"), "Semua kategori"),
                    option<>(
                        (value = "Harga Kami Beli · Emas Batangan", selected = category == "Harga Kami Beli · Emas Batangan"),
                        "Harga Kami Beli · Emas Batangan"
                    ),
                    option<>(
                        (value = "Harga Kami Beli · Perhiasan Emas", selected = category == "Harga Kami Beli · Perhiasan Emas"),
                        "Harga Kami Beli · Perhiasan Emas"
                    ),
                    option<>(
                        (value    = "Harga Kami Beli · Logam Mulia Lain",
                         selected = category == "Harga Kami Beli · Logam Mulia Lain"),
                        "Harga Kami Beli · Logam Mulia Lain"
                    ),
                    option<>((value = "Harga Kami Jual", selected = category == "Harga Kami Jual"), "Harga Kami Jual")
                )
            ),
            button<(class_ = "btn secondary", type = "submit")>{"↻ Muat harga"}
        ),
        section<(class_ = "card price-catalog-card")>(
            header<(class_ = "card-head")>(
                div_<>(
                    h3<>{"Daftar harga"},
                    p<(class_ = "muted")>{"Masukkan harga IDR sesuai unit produk. Simpan perubahan satu per satu."}
                ),
                span<(class_ = "spacer")>{},
                span<(id = "price-save-feedback", class_ = "price-updated-note", aria_live = "polite")>{"Harga referensi demo"}
            ),
            div_<(id = "price-management-rows", class_ = "price-editor-list")>{PriceTable(branchId, true, currentRole, category)}
        ),
        div_<(id = "price-audit-log", class_ = "card price-audit-card")>(
            header<(class_ = "card-head")>(div_<>(
                h3<>{"Riwayat perubahan"},
                p<(class_ = "muted")>{"Identitas pengubah dan waktu pembaruan tersimpan di mock store."}
            )),
            div_<(class_ = "card-body")>(div_<(class_ = "empty compact-empty")>(
                div_<(class_ = "icon")>{"◷"}, h4<>{"Belum ada perubahan harga"}, p<>{"Pembaruan harga demo akan muncul di sini."}
            ))
        )
    );

    return AppShell(
        "prices", "Kelola Harga", "Pengaturan katalog harga dengan batas akses berbasis cabang", content, currentRole
    );
}
