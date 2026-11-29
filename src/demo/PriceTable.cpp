#include <mup/html.h>

#include <string>
#include <vector>

std::string PriceTable(std::string branchId, bool editable, std::string currentRole, std::string category) {
    using namespace mup::html;

    struct Price {
        std::string id;
        std::string category;
        std::string product;
        std::string amount;
        std::string unit;
        std::string information;
    };

    std::vector<Price> prices = {
        {"lm-certi-2026", "Harga Kami Beli · Emas Batangan", "LM Certi (2026)", "2.465.636", "/g", "LM Certi tahun 2026"},
        {"lm-certi-2024-2025", "Harga Kami Beli · Emas Batangan", "LM Certi (2024–2025)", "2.325.636", "/g", "LM Certi tahun 2024–2025"},
        {"lm-certi-2021-2023", "Harga Kami Beli · Emas Batangan", "LM Certi (2021–2023)", "2.305.636", "/g", "LM Certi tahun 2021–2023"},
        {"lm-certi-2018-2020", "Harga Kami Beli · Emas Batangan", "LM Certi (2018–2020)", "2.295.636", "/g", "LM Certi tahun 2018–2020"},
        {"lm-retro", "Harga Kami Beli · Emas Batangan", "LM Retro", "2.280.636", "/g", "LM Retro tahun 2015 ke atas"},
        {"ubs", "Harga Kami Beli · Emas Batangan", "UBS", "2.270.636", "/g", "UBS dengan logo terbaru"},
        {"gold-bar-999", "Harga Kami Beli · Emas Batangan", "Gold Bar (99.9%)", "2.255.636", "/g", "Kondisi fisik memengaruhi harga beli"},
        {"gold-bar-990", "Harga Kami Beli · Emas Batangan", "Gold Bar (99%)", "2.245.636", "/g", "Kondisi fisik memengaruhi harga beli"},
        {"jewelry-k24-999", "Harga Kami Beli · Perhiasan Emas", "K24 · 99.9%", "2.245.636", "/g", "Kemurnian 99.9%"},
        {"jewelry-k24-990", "Harga Kami Beli · Perhiasan Emas", "K24 · 99%", "2.235.636", "/g", "Kemurnian 99%"},
        {"jewelry-k23", "Harga Kami Beli · Perhiasan Emas", "K23", "1.949.000", "/g", ""},
        {"jewelry-k22", "Harga Kami Beli · Perhiasan Emas", "K22", "1.863.553", "/g", ""},
        {"jewelry-k21", "Harga Kami Beli · Perhiasan Emas", "K21", "1.780.141", "/g", ""},
        {"jewelry-k20", "Harga Kami Beli · Perhiasan Emas", "K20", "1.694.694", "/g", ""},
        {"jewelry-k19", "Harga Kami Beli · Perhiasan Emas", "K19", "1.609.248", "/g", ""},
        {"jewelry-k18", "Harga Kami Beli · Perhiasan Emas", "K18", "1.525.835", "/g", ""},
        {"jewelry-k17", "Harga Kami Beli · Perhiasan Emas", "K17", "1.440.388", "/g", ""},
        {"jewelry-k16", "Harga Kami Beli · Perhiasan Emas", "K16", "1.354.942", "/g", ""},
        {"jewelry-k15", "Harga Kami Beli · Perhiasan Emas", "K15", "1.271.529", "/g", ""},
        {"jewelry-k14", "Harga Kami Beli · Perhiasan Emas", "K14", "1.186.083", "/g", ""},
        {"jewelry-k13", "Harga Kami Beli · Perhiasan Emas", "K13", "1.100.636", "/g", ""},
        {"jewelry-k12", "Harga Kami Beli · Perhiasan Emas", "K12", "1.017.223", "/g", ""},
        {"jewelry-k11", "Harga Kami Beli · Perhiasan Emas", "K11", "931.777", "/g", ""},
        {"jewelry-k10", "Harga Kami Beli · Perhiasan Emas", "K10", "846.330", "/g", ""},
        {"jewelry-k9", "Harga Kami Beli · Perhiasan Emas", "K9", "762.918", "/g", ""},
        {"jewelry-k8", "Harga Kami Beli · Perhiasan Emas", "K8", "677.471", "/g", ""},
        {"jewelry-k7", "Harga Kami Beli · Perhiasan Emas", "K7", "592.024", "/g", ""},
        {"jewelry-k6", "Harga Kami Beli · Perhiasan Emas", "K6", "508.612", "/g", ""},
        {"jewelry-k5", "Harga Kami Beli · Perhiasan Emas", "K5", "423.165", "/g", ""},
        {"jewelry-k4", "Harga Kami Beli · Perhiasan Emas", "K4", "337.718", "/g", ""},
        {"jewelry-k3", "Harga Kami Beli · Perhiasan Emas", "K3", "254.306", "/g", ""},
        {"jewelry-k2", "Harga Kami Beli · Perhiasan Emas", "K2", "168.859", "/g", ""},
        {"silver-ingot", "Harga Kami Beli · Logam Mulia Lain", "Silver · Silver Ingot", "29.435", "/g", ""},
        {"silver-high", "Harga Kami Beli · Logam Mulia Lain", "Silver · High", "25.230", "/g", ""},
        {"silver-low", "Harga Kami Beli · Logam Mulia Lain", "Silver · Low", "20.184", "/g", ""},
        {"platinum-high", "Harga Kami Beli · Logam Mulia Lain", "Platinum · High", "702.661", "/g", ""},
        {"platinum-low", "Harga Kami Beli · Logam Mulia Lain", "Platinum · Low", "562.129", "/g", ""},
        {"palladium-high", "Harga Kami Beli · Logam Mulia Lain", "Palladium · High", "468.441", "/g", ""},
        {"palladium-low", "Harga Kami Beli · Logam Mulia Lain", "Palladium · Low", "327.908", "/g", ""},
        {"rhodium-high", "Harga Kami Beli · Logam Mulia Lain", "Rhodium · High", "1.873.762", "/g", ""},
        {"rhodium-low", "Harga Kami Beli · Logam Mulia Lain", "Rhodium · Low", "1.733.230", "/g", ""},
        {"iridium-high", "Harga Kami Beli · Logam Mulia Lain", "Iridium · High", "1.311.633", "/g", ""},
        {"iridium-low", "Harga Kami Beli · Logam Mulia Lain", "Iridium · Low", "1.171.101", "/g", ""},
        {"ruthenium-high", "Harga Kami Beli · Logam Mulia Lain", "Ruthenium · High", "120.000", "/g", ""},
        {"ruthenium-low", "Harga Kami Beli · Logam Mulia Lain", "Ruthenium · Low", "102.000", "/g", ""},
        {"tantalum", "Harga Kami Beli · Logam Mulia Lain", "Tantalum", "1.600.000", "/kg", ""},
        {"sell-gold-material", "Harga Kami Jual", "Gold Material", "2.375.636", "/g", ""},
        {"sell-silver-material", "Harga Kami Jual", "Silver Material", "33.640", "/g", ""}
    };

    const bool canEdit =
        (currentRole == "Branch Leader" && branchId == "BDG-DAGO") ||
        currentRole == "Management";
    std::string rows;
    for (const auto &price : prices) {
        if (category == "gold" &&
            price.category != "Harga Kami Beli · Emas Batangan" &&
            price.category != "Harga Kami Beli · Perhiasan Emas") continue;
        if (category == "other" && price.category != "Harga Kami Beli · Logam Mulia Lain") continue;
        if (category == "sell" && price.category != "Harga Kami Jual") continue;
        if (category != "all" && category != "gold" && category != "other" && category != "sell" &&
            price.category != category) continue;
        std::string action;
        std::string priceCell = "Rp " + price.amount;
        if (editable && canEdit) {
            const std::string endpoint = "demo/prices/" + branchId + "/" + price.id;
            action = button<(class_ = "btn primary sm", type = "submit")>{"Simpan"};
            priceCell = input<>(
                (
                    type = "number",
                    name_ = "price",
                    value = price.amount,
                    min = "1",
                    step = "1",
                    aria_label = "Harga " + price.product
                )
            );
            rows += tr<>(
                (id = std::string("price-row-") + price.id),
                td<>{price.product},
                td<>{price.category},
                td<>(
                    form<>(
                        (
                            class_ = "price-edit-form",
                            hx_put = endpoint,
                            hx_target = "#price-row-" + price.id,
                            hx_swap = "outerHTML"
                        ),
                        priceCell,
                        action
                    )
                ),
                td<>{price.unit},
                td<>{ "27 Nov 2026 · 09:00" },
                td<>{"ILE Demo"}
            );
        } else {
            rows += tr<>(
                td<>{price.product},
                td<>{price.category},
                td<(class_ = "num")>{priceCell},
                td<>{price.unit},
                td<>{"27 Nov 2026 · 09:00"},
                td<>{"ILE Demo"}
            );
        }
    }

    return div_<(class_ = "table-wrap")>(
        table<(class_ = "tbl price-table")>(
            thead<>(tr<>(th<>{"Produk"}, th<>{"Kategori"}, th<>{"Harga IDR"}, th<>{"Unit"}, th<>{"Diperbarui"}, th<>{"Diubah oleh"})),
            tbody<>{rows}
        )
    );
}
