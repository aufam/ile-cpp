module;

#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <mup/html.h>

module ile;
using namespace mup::html;

static auto escape_price_html(std::string_view value) -> std::string {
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

static auto format_price_idr(long long amount) -> std::string {
    const auto  digits    = std::to_string(amount);
    std::string formatted = "Rp ";
    for (std::size_t i = 0; i < digits.size(); ++i) {
        if (i > 0 && (digits.size() - i) % 3 == 0)
            formatted += '.';
        formatted += digits[i];
    }
    return formatted;
}

static auto format_price_purity(double purity) -> std::string {
    std::ostringstream output;
    output << std::fixed << std::setprecision(1) << purity * 100.0 << '%';
    return output.str();
}

static auto price_item_row(const ile::PriceListItem &item, bool may_edit) -> std::string {
    std::string price_cell;
    if (may_edit) {
        std::string accessible_label = "Harga " + escape_price_html(item.name);
        if (!item.variant.empty())
            accessible_label += " " + escape_price_html(item.variant);

        price_cell = label<(class_ = "price-edit-form")>(input<>(
            class_ = "input price-edit-input",
            type   = "number",
            name   = "price_" + std::to_string(item.item_id),
            min    = "1",
            step   = "1",
            required,
            value      = item.price > 0 ? std::to_string(item.price) : std::string{},
            aria_label = std::move(accessible_label)
        ));
    } else {
        price_cell = item.price > 0 ? format_price_idr(item.price) : "Belum ditetapkan";
    }

    return tr<>(
        td<>(strong<>{escape_price_html(item.name)}),
        td<>{item.variant.empty() ? "—" : escape_price_html(item.variant)},
        td<>{item.purity > 0.0 ? format_price_purity(item.purity) : "—"},
        td<>{item.unit == ile::WeightUnit::Kilogram ? "kg" : "g"},
        td<(class_ = "num")>{std::move(price_cell)}
    );
}

auto ile::html::Prices(
    const Employee &employee, const Branch &branch, const std::vector<PriceBranch> &branches, const BranchPriceList &price_list
) -> std::string {
    // Keep the page readable to everyone while exposing inputs only to authorized price editors.
    const bool may_edit = employee.role == Role::Management || employee.role == Role::HR || employee.role == Role::BranchLeader;

    std::string branch_options;
    for (const auto &option_branch : branches) {
        branch_options += option<>(
            value    = std::to_string(option_branch.id),
            selected = option_branch.id == price_list.branch_id,
            escape_price_html(option_branch.name)
        );
    }

    std::string branch_filter;
    if ((employee.role == Role::Management || employee.role == Role::HR) && !branches.empty()) {
        branch_filter = form<(class_ = "calendar-scope-filters", action = "prices", method = "get")>(
            label<(class_ = "field")>(
                span<(class_ = "lbl")>{"Pilih cabang"},
                mup::html::select<>((class_ = "select", name = "branch_id"), std::move(branch_options))
            ),
            button<(class_ = "btn secondary", type = "submit")>{"Tampilkan harga"}
        );
    }

    const std::string permission_note =
        employee.role == Role::Management     ? "Management dapat menerbitkan harga untuk setiap cabang."
        : employee.role == Role::HR           ? "HR dapat menerbitkan harga untuk setiap cabang."
        : employee.role == Role::BranchLeader ? "Anda dapat menerbitkan harga untuk cabang ini saja."
                                              : "Harga ditampilkan sebagai informasi dan tidak dapat diubah dari akun ini.";

    std::string published_by;
    if (!price_list.created_by.empty())
        published_by = " · Diterbitkan oleh " + escape_price_html(price_list.created_by);

    std::string catalog_rows;
    for (const auto &item : price_list.items)
        catalog_rows += price_item_row(item, may_edit);
    if (price_list.items.empty()) {
        catalog_rows = tr<>(td<>(colspan = "5", "Katalog produk belum tersedia."));
    }

    std::string publish_button;
    if (may_edit && !price_list.items.empty())
        publish_button = button<(class_ = "btn primary sm", type = "submit")>{"Terbitkan harga"};

    const auto catalog_card = section<(class_ = "card price-catalog-card")>(
        div_<(class_ = "card-head")>(
            div_<>(
                h3<>{"Katalog produk"},
                p<(class_ = "muted")>{std::to_string(price_list.items.size()) + " produk dalam daftar harga"}
            ),
            std::move(publish_button)
        ),
        div_<(class_ = "table-wrap price-editor-list")>(table<(class_ = "tbl price-table")>(
            thead<>(tr<>(th<>{"Produk"}, th<>{"Varian"}, th<>{"Kadar"}, th<>{"Satuan"}, th<(class_ = "num")>{"Harga"})),
            tbody<>{std::move(catalog_rows)}
        )),
        div_<(class_ = "price-catalog-note")>{
            "Setiap penerbitan membuat versi harga baru dan menyimpan harga sebelumnya sebagai riwayat."
        }
    );

    std::string catalog;
    if (may_edit && !price_list.items.empty()) {
        catalog = form<(class_ = "price-catalog-form", action = "prices", method = "post", hx_post = "prices")>(
            input<>(type = "hidden", name = "action", value = "publish"),
            input<>(type = "hidden", name = "branch_id", value = std::to_string(price_list.branch_id)),
            catalog_card
        );
    } else {
        catalog = catalog_card;
    }

    std::string content = div_<>(
        class_ = "prices-page",
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"KATALOG HARGA"},
                h2<(class_ = "page-heading")>{escape_price_html(price_list.branch_name)},
                p<(class_ = "page-lead")>{"Harga berlaku untuk transaksi di cabang yang dipilih."}
            ),
            div_<(class_ = "action-row")>(
                span<(class_ = "badge blue")>(span<(class_ = "dot")>{}, price_list.id > 0 ? "Harga aktif" : "Belum diterbitkan")
            )
        ),
        std::move(branch_filter),
        div_<(class_ = "role-permission-note")>(span<(aria_hidden = "true")>{"ⓘ"}, span<>{permission_note}),
        section<(class_ = "card pad price-disclaimer")>(
            div_<>(
                class_ = "transaction-panel-heading",
                span<(class_ = "eyebrow")>{"DAFTAR HARGA BERLAKU"},
                h3<>{escape_price_html(price_list.branch_name)},
                p<>{"Harga dalam Rupiah untuk satuan katalog yang tertera."}
            ),
            div_<(class_ = "price-updated-note")>(
                "Tanggal berlaku: ",
                price_list.effective_date.empty() ? "Belum tersedia" : escape_price_html(price_list.effective_date),
                std::move(published_by)
            )
        ),
        branches.empty() ? div_<(class_ = "card pad compact-empty")>{"Belum ada cabang yang dapat ditampilkan."}
                         : std::move(catalog)
    );

    return App(Page::Prices, employee, branch, std::move(content));
}
