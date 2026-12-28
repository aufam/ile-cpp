#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/url.hpp>
#include <boost/uuid.hpp>
#include <filesystem>
#include <iostream>

import brb;
import brb.static_files;
import brb.multipart;
import cpx;
import ile;

template <typename... Ts>
void bind_params(boost::urls::params_view params, std::tuple<cpx::TagFor<Ts &, cpx::Tag>...> tpl) {
    cpx::tuple_for_each(tpl, [&](auto &t) {
        const cpx::Tag &tag   = t.tag;
        auto           &value = t.value;

        bool has_key = params.count(tag.key);
        if (!has_key && tag.skipmissing)
            return;
        if (!has_key)
            throw std::invalid_argument("missing required params `" + std::string(tag.key) + "`");

        using T  = std::decay_t<decltype(value)>;
        auto str = params.get_or(tag.key, "");
        if constexpr (std::is_same_v<bool, T>) {
            if (str == "true")
                value = true;
            else if (str == "false")
                value = false;
            else
                throw std::invalid_argument("invalid boolean value for `" + std::string(tag.key) + "`");
        } else if constexpr (std::is_floating_point_v<T>) {
            value = (T)std::stod(std::string(str));
        } else if constexpr (std::is_integral_v<T>) {
            value = (T)std::stoll(std::string(str));
        } else if constexpr (std::is_same_v<T, std::string>) {
            value = std::string(str);
        }
    });
}

template <typename... Ts>
void bind_params(std::string_view raw, std::tuple<cpx::TagFor<Ts &, cpx::Tag>...> tpl) {
    const auto form = boost::urls::parse_query(raw);
    if (!form)
        throw std::invalid_argument("failed to parse form: " + form.error().message());
    bind_params(*form, tpl);
}

int main() {
    boost::asio::io_context io;
    brb::Engine             engine{io};

    ile::Repository repo = {"database.db", 8};

    const auto logger = brb::middlewares::logger{};

    const auto recover = [](brb::Context &c) -> brb::awaitable<void> {
        try {
            co_await c.next();
        } catch (std::invalid_argument &e) {
            auto &res = c.response_string();
            res.set(brb::field::content_type, "text/html; charset=utf-8");
            res.body() = ile::html::Toast(e.what());
        } catch (boost::system::system_error &e) {
            c.res().result(brb::status::internal_server_error);
            c.res().reason(e.code().message());
        } catch (std::exception &e) {
            c.res().result(brb::status::internal_server_error);
            std::cerr << "recover: " << e.what() << std::endl;
        } catch (...) {
            c.res().result(brb::status::internal_server_error);
            std::cerr << "recover: " << "unknown error" << std::endl;
        }
    };

    const auto static_files = brb::middlewares::static_files{
        .dir           = "static",
        .last_modified = true,
    };

    const auto form_urlencoded = brb::middlewares::require_content_type{
        .content_types = {"application/x-www-form-urlencoded"},
    };

    const auto form_multipart = brb::middlewares::require_content_type{
        .content_types = {"multipart/form-data"},
    };

    const auto session = [&](brb::Context &c) -> brb::awaitable<void> {
        std::string session_id = c.cookie("ile");
        if (session_id.empty())
            co_return co_await c.redirect("login");

        c.set("session_id", session_id);
        c.set("employee", co_await repo.get_employee(session_id));
        co_await c.next();
    };

    engine.use(logger, recover, static_files);

    engine.GET("/", session, [&](brb::Context &c) -> brb::awaitable<void> {
        co_await c.redirect(ile::to_string(co_await repo.get_last_page(c.get("session_id"))));
    });

    engine.GET("/login", [&](brb::Context &c) -> brb::awaitable<void> { co_await c.HTML(ile::html::Login()); });

    engine.POST("/login", form_urlencoded, [&](brb::Context &c) -> brb::awaitable<void> {
        auto r = boost::urls::parse_query(co_await c.body_string());
        if (!r)
            co_return co_await c.HTML(ile::html::Toast("invalid request"));

        std::string session_id = c.cookie("ile");
        if (!session_id.empty())
            co_await repo.logout(session_id); // delete existing

        session_id = co_await repo.login(r->get_or("identity"), r->get_or("password"));

        c.set_cookie({
            .name  = "ile",
            .value = session_id,
        });

        auto page = ile::to_string(co_await repo.get_last_page(session_id));
        c.res().set("HX-Redirect", page);
    });

    engine.GET("/logout", session, [&](brb::Context &c) -> brb::awaitable<void> {
        co_await repo.logout(c.get("session_id"));
        co_await c.redirect("login");
    });

    engine.GET("/dashboard", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto &e = c.get<ile::Employee>("employee");
        auto  b = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);
        co_await c.HTML(ile::html::Dashboard(e, b));
    });

    engine.GET("/transactions", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto  id   = c.url.params().get_or("id", "");
        auto  mode = c.url.params().get_or("mode", "");
        auto &e    = c.get<ile::Employee>("employee");
        auto  b    = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);
        if (!id.empty()) {
            auto step = c.url.params().get_or("step", "customer");
            auto r    = co_await repo.get_transaction(e, std::stoi(id));
            auto it   = co_await repo.get_catalog_items();
            co_await c.HTML(ile::html::TransactionDetail(e, b, r, it, step));
        } else if (mode == "create") {
            if (e.role != ile::Role::BranchStaff && e.role != ile::Role::BranchLeader)
                throw std::invalid_argument("only branch staff and branch leaders can add customers");
            co_await c.HTML(ile::html::AddCustomer(e, b));
        } else {
            const ile::TransactionFilters filters;
            const auto                    branches     = co_await repo.get_price_branches(e);
            const auto                    transactions = co_await repo.get_transactions(e, filters);
            co_await c.HTML(ile::html::Transactions(e, b, transactions, filters, branches));
        }
    });

    engine.POST("/transactions", form_urlencoded, session, [&](brb::Context &c) -> brb::awaitable<void> {
        const auto request_body = co_await c.body_string();
        if (!boost::urls::parse_query(request_body))
            co_return co_await c.HTML(ile::html::Toast("Invalid transaction form."));
        boost::urls::encoding_opts form_encoding;
        form_encoding.space_as_plus = true;
        const std::optional<boost::urls::params_view> request{std::in_place, request_body, form_encoding};

        auto      &employee = c.get<ile::Employee>("employee");
        const auto action   = request->get_or("action", "");
        const auto id_value = std::string(c.url.params().get_or("id", ""));
        if (!id_value.empty()) {
            const auto transaction_id = std::stoll(id_value);
            if (transaction_id <= 0)
                throw std::invalid_argument("choose a valid transaction");
            const auto raw_step = c.url.params().get_or("step", "customer");
            const auto step     = (raw_step == "add" || raw_step == "review" || raw_step == "payment" || raw_step == "customer")
                                      ? std::string(raw_step)
                                      : std::string("customer");

            if (action == "update-customer") {
                const auto type_value = std::string(request->get_or("type", ""));
                if (type_value != "0" && type_value != "1")
                    throw std::invalid_argument("choose whether to buy from or sell to the customer");
                co_await repo.update_transaction_customer(
                    employee,
                    transaction_id,
                    request->get_or("customer_identifier", ""),
                    request->get_or("customer_name", ""),
                    request->get_or("customer_source", ""),
                    static_cast<ile::TransactionType>(std::stoll(type_value))
                );
            } else if (action == "add-item" || action == "update-item") {
                const auto weight_text     = std::string(request->get_or("weight_grams", ""));
                const auto purity_text     = std::string(request->get_or("purity_percent", ""));
                const auto condition_text  = std::string(request->get_or("condition", "0"));
                const auto subtotal_text   = std::string(request->get_or("subtotal", ""));
                const auto adjustment_text = std::string(request->get_or("adjustment", "0"));
                const auto notes           = request->get_or("appraisal_notes", "");

                if (subtotal_text.empty())
                    throw std::invalid_argument("enter an estimated value");

                double weight = 0.0;
                if (!weight_text.empty()) {
                    std::size_t weight_used = 0;
                    weight                  = std::stod(weight_text, &weight_used);
                    if (weight_used != weight_text.size() || !std::isfinite(weight) || weight < 0 ||
                        weight > static_cast<double>(std::numeric_limits<long long>::max()) / 1000.0)
                        throw std::invalid_argument("enter a valid weight value");
                }

                double purity = 0.0;
                if (!purity_text.empty()) {
                    std::size_t purity_used = 0;
                    purity                  = std::stod(purity_text, &purity_used);
                    if (purity_used != purity_text.size() || !std::isfinite(purity) || purity < 0.0 || purity > 100.0)
                        throw std::invalid_argument("enter a valid purity value");
                }

                const auto condition  = condition_text.empty() ? 0LL : std::stoll(condition_text);
                const auto subtotal   = std::stoll(subtotal_text);
                const auto adjustment = adjustment_text.empty() ? 0LL : std::stoll(adjustment_text);
                if (condition < 0 || condition > 4 || subtotal <= 0 || adjustment < 0)
                    throw std::invalid_argument("enter valid condition, estimated value, and adjustment values");
                const auto weight_mg = static_cast<long long>(std::llround(weight * 1000.0));

                if (action == "add-item") {
                    const auto catalog_item_id = std::stoll(std::string(request->get_or("item_id", "")));
                    co_await repo.add_transaction_item(
                        employee,
                        transaction_id,
                        catalog_item_id,
                        weight_mg,
                        purity / 100.0,
                        static_cast<ile::ItemCondition>(condition),
                        adjustment,
                        subtotal,
                        notes
                    );
                } else {
                    const auto item_id = std::stoll(std::string(request->get_or("item_id", "")));
                    co_await repo.update_transaction_item(
                        employee,
                        transaction_id,
                        item_id,
                        weight_mg,
                        purity / 100.0,
                        static_cast<ile::ItemCondition>(condition),
                        adjustment,
                        subtotal,
                        notes
                    );
                }
            } else if (action == "remove-item") {
                const auto item_id = std::stoll(std::string(request->get_or("item_id", "")));
                co_await repo.remove_transaction_item(employee, transaction_id, item_id);
            } else if (action == "review") {
                co_await repo.advance_transaction_to_review(employee, transaction_id);
            } else if (action == "measurements") {
                co_await repo.return_transaction_to_measurements(employee, transaction_id);
            } else if (action == "submit") {
                co_await repo.submit_transaction(employee, transaction_id);
            } else if (action == "payment") {
                const auto method = std::stoll(std::string(request->get_or("method", "")));
                if (method < 0 || method > 2)
                    throw std::invalid_argument("choose a valid payment method");
                const auto current = co_await repo.get_transaction(employee, transaction_id);
                co_await repo.record_transaction_payment(
                    employee, transaction_id, static_cast<ile::PaymentMethod>(method), current.total - current.paid_amount
                );
            } else if (action == "cancel") {
                co_await repo.cancel_transaction(employee, transaction_id);
            } else {
                throw std::invalid_argument("unknown transaction action");
            }

            if (c.req().find("HX-Request") == c.req().end())
                co_return co_await c.redirect("transactions?id=" + std::to_string(transaction_id) + "&step=" + step);

            const auto updated = co_await repo.get_transaction(employee, transaction_id);
            const auto branch  = employee.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(employee.branch_id);
            const auto catalog = co_await repo.get_catalog_items();
            co_await c.HTML(ile::html::TransactionDetailPartial(employee, branch, updated, catalog, step));
            co_return;
        }

        if (action == "create") {
            const auto type_value = std::string(request->get_or("type", ""));
            if (type_value != "0" && type_value != "1")
                throw std::invalid_argument("choose whether to buy from or sell to the customer");

            auto id = co_await repo.create_transaction_draft(
                employee,
                request->get_or("customer_identifier", ""),
                request->get_or("customer_name", ""),
                request->get_or("customer_source", ""),
                static_cast<ile::TransactionType>(std::stoll(type_value))
            );
            c.res().set("HX-Redirect", "transactions?id=" + std::to_string(id));
            co_return;
        }

        if (action != "filter")
            throw std::invalid_argument("unknown transaction action");

        ile::TransactionFilters filters;
        filters.date_from     = request->get_or("date_from", "");
        filters.date_to       = request->get_or("date_to", "");
        filters.appraiser     = request->get_or("appraiser", "");
        filters.customer_name = request->get_or("customer_name", "");
        filters.item_name     = request->get_or("item_name", "");

        const auto valid_date_shape = [](const std::string &value) {
            if (value.empty())
                return true;
            if (value.size() != 10 || value[4] != '-' || value[7] != '-')
                return false;
            for (std::size_t index = 0; index < value.size(); ++index) {
                if (index != 4 && index != 7 && (value[index] < '0' || value[index] > '9'))
                    return false;
            }
            return true;
        };
        if (!valid_date_shape(filters.date_from) || !valid_date_shape(filters.date_to))
            throw std::invalid_argument("use dates in YYYY-MM-DD format");
        if (!filters.date_from.empty() && !filters.date_to.empty() && filters.date_from > filters.date_to)
            throw std::invalid_argument("the start date must be on or before the end date");

        const auto branch_id = std::string(request->get_or("branch_id", ""));
        if (!branch_id.empty()) {
            filters.branch_id = std::stoll(branch_id);
            if (filters.branch_id < 0)
                throw std::invalid_argument("choose a valid branch");
        }

        const auto type_value = std::string(request->get_or("type", "-1"));
        filters.type          = std::stoll(type_value);
        if (filters.type < -1 || filters.type > 1)
            throw std::invalid_argument("choose a valid transaction type");

        const auto transactions = co_await repo.get_transactions(employee, filters);
        co_await c.HTML(ile::html::TransactionHistoryPartial(employee, transactions));
    });

    engine.POST("/transactions/photo", form_multipart, session, [&](brb::Context &c) -> brb::awaitable<void> {
        const auto id_value       = std::string(c.url.params().get_or("id", ""));
        const auto transaction_id = std::stoll(id_value);
        if (transaction_id <= 0)
            throw std::invalid_argument("choose a valid transaction");
        auto &employee = c.get<ile::Employee>("employee");
        if (employee.role != ile::Role::BranchStaff && employee.role != ile::Role::BranchLeader)
            throw std::invalid_argument("only branch staff and branch leaders can edit transactions");
        const auto current = co_await repo.get_transaction(employee, transaction_id);
        if (!current.is_today || current.status == ile::TransactionStatus::Completed ||
            current.status == ile::TransactionStatus::Cancelled || current.payment_status != ile::PaymentStatus::Unpaid ||
            current.paid_amount != 0)
            throw std::invalid_argument("only today's unpaid transactions can be edited");

        brb::multipart::Reader                       reader(c);
        std::unordered_map<std::string, std::string> fields;
        std::string                                  image_path;
        std::string                                  image_file;
        cpx::defer                                   cleanup_image = [&]() {
            if (!image_file.empty()) {
                std::error_code error;
                std::filesystem::remove(image_file, error);
            }
        };
        while (true) {
            auto part_value = co_await reader.next();
            if (!part_value)
                break;

            auto &part                               = *part_value;
            const auto [disposition, name, filename] = part.disposition();
            (void)disposition;
            if (name != "image") {
                fields[name] = part.body_string();
                continue;
            }
            if (filename.empty() || !image_path.empty())
                throw std::invalid_argument("choose one measurement photo to upload");

            auto content_type = std::string(part.headers[brb::field::content_type]);
            if (const auto semicolon = content_type.find(';'); semicolon != std::string::npos)
                content_type.resize(semicolon);
            std::string extension;
            if (content_type == "image/jpeg")
                extension = ".jpg";
            else if (content_type == "image/png")
                extension = ".png";
            else if (content_type == "image/webp")
                extension = ".webp";
            else if (content_type == "image/heic")
                extension = ".heic";
            else if (content_type == "image/heif")
                extension = ".heif";
            else
                throw std::invalid_argument("upload a JPEG, PNG, WebP, HEIC, or HEIF image");

            const auto filename_id = boost::uuids::to_string(boost::uuids::random_generator()());
            image_file             = "static/images/appraisal/" + filename_id + extension;
            image_path             = "images/appraisal/" + filename_id + extension;
            std::filesystem::create_directories("static/images/appraisal");
            auto saved_file = part.body_file(image_file);
            if (std::filesystem::file_size(image_file) > 10 * 1024 * 1024) {
                std::filesystem::remove(image_file);
                image_path.clear();
                image_file.clear();
                throw std::invalid_argument("measurement photos must be 10 MB or smaller");
            }
        }

        const auto item_value = fields.find("item_id");
        const auto kind_value = fields.find("photo_kind");
        if (image_path.empty() || item_value == fields.end() || kind_value == fields.end())
            throw std::invalid_argument("select an item and photo type, then choose a photo");
        const auto item_id = std::stoll(item_value->second);
        const auto kind    = std::stoll(kind_value->second);
        if (kind < 0 || kind > 2)
            throw std::invalid_argument("choose a valid photo type");

        co_await repo.update_transaction_photo(
            employee, transaction_id, item_id, static_cast<ile::MeasurementPhotoKind>(kind), image_path
        );
        image_file.clear();

        const auto raw_step = c.url.params().get_or("step", "review");
        const auto step     = (raw_step == "add" || raw_step == "review" || raw_step == "payment" || raw_step == "customer")
                                  ? std::string(raw_step)
                                  : std::string("review");

        if (c.req().find("HX-Request") == c.req().end())
            co_return co_await c.redirect("../transactions?id=" + std::to_string(transaction_id) + "&step=" + step);
        const auto updated = co_await repo.get_transaction(employee, transaction_id);
        const auto branch  = employee.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(employee.branch_id);
        const auto catalog = co_await repo.get_catalog_items();
        co_await c.HTML(ile::html::TransactionDetailPartial(employee, branch, updated, catalog, step));
    });

    engine.GET("/attendance", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto  mode = c.url.params().get_or("mode", "");
        auto &e    = c.get<ile::Employee>("employee");
        auto  b    = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);
        co_await c.HTML(ile::html::Attendance(e, b, mode));
    });

    engine.GET("/presentation", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto  id = c.url.params().get_or("id", "");
        auto &e  = c.get<ile::Employee>("employee");

        if (id.empty()) {
            if (e.role != ile::Role::BranchStaff && e.role != ile::Role::BranchLeader)
                throw std::invalid_argument("the presentation picker is only available to branch staff and branch leaders");
            auto b = co_await repo.get_branch(e.branch_id);
            auto l = co_await repo.get_presentable_transactions(e);
            co_await c.HTML(ile::html::Presentation(e, b, l));
        } else {
            auto t = co_await repo.get_transaction(e, std::stoi(id));
            co_await c.HTML(ile::html::CustomerPresentation(t));
        }
    });

    engine.GET("/prices", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto &e = c.get<ile::Employee>("employee");
        auto  b = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);
        auto  l = co_await repo.get_price_branches(e);
        if (l.empty())
            throw std::invalid_argument("no branches are available for this account");

        const auto requested_branch = c.url.params().get_or("branch_id", "");
        const auto selected_branch  = e.role == ile::Role::Management || e.role == ile::Role::HR
                                          ? (requested_branch.empty() ? l.front().id : std::stoll(std::string(requested_branch)))
                                          : e.branch_id;
        const auto price_list       = co_await repo.get_branch_price_list(e, selected_branch);

        co_await c.HTML(ile::html::Prices(e, b, l, price_list));
    });

    engine.GET("/employees", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto &employee = c.get<ile::Employee>("employee");
        if (employee.role != ile::Role::Management && employee.role != ile::Role::HR)
            throw std::invalid_argument("employee management is only available to Management and HR");

        const ile::Branch branch{};
        const auto        data             = co_await repo.get_employee_admin_data(employee);
        const auto        requested_branch = c.url.params().get_or("branch_id", "");
        const auto        branch_filter_id = requested_branch.empty() ? (data.branches.empty() ? 0LL : data.branches.front().id)
                                                                      : std::stoll(std::string(requested_branch));
        if (branch_filter_id < 0 ||
            (branch_filter_id > 0 && std::none_of(
                                         data.branches.begin(),
                                         data.branches.end(),
                                         [&](const ile::PriceBranch &available) { return available.id == branch_filter_id; }
                                     )))
            throw std::invalid_argument("select a valid branch filter");
        co_await c.HTML(ile::html::EmployeeManagement(employee, branch, data, branch_filter_id));
    });

    engine.POST("/employees", form_urlencoded, session, [&](brb::Context &c) -> brb::awaitable<void> {
        const auto request = boost::urls::parse_query(co_await c.body_string());
        if (!request)
            co_return co_await c.HTML(ile::html::Toast("Invalid employee form."));

        auto &actor = c.get<ile::Employee>("employee");
        if (actor.role != ile::Role::Management && actor.role != ile::Role::HR)
            throw std::invalid_argument("employee management is only available to Management and HR");

        const auto action = request->get_or("action", "");
        if (action == "add") {
            const auto role_value   = std::string(request->get_or("role", ""));
            const auto branch_value = std::string(request->get_or("branch_id", ""));
            const auto branch_id    = branch_value.empty() ? 0LL : std::stoll(branch_value);
            const auto salary       = std::stoll(std::string(request->get_or("salary", "0")));
            if (role_value.empty())
                throw std::invalid_argument("select an employee role");
            const auto role_number = std::stoll(role_value);
            if (role_number < 0 || role_number > 3)
                throw std::invalid_argument("select a valid employee role");

            co_await repo.add_employee(
                actor,
                request->get_or("nik", ""),
                request->get_or("name", ""),
                request->get_or("password", ""),
                static_cast<ile::Role>(role_number),
                branch_id,
                salary
            );
        } else if (action == "change-role") {
            const auto employee_id = std::stoll(std::string(request->get_or("employee_id", "")));
            const auto role_value  = std::stoll(std::string(request->get_or("role", "")));
            const auto branch_id   = std::stoll(std::string(request->get_or("branch_id", "0")));
            if (role_value < 0 || role_value > 3)
                throw std::invalid_argument("select a valid employee role");
            co_await repo.change_employee_role(actor, employee_id, static_cast<ile::Role>(role_value), branch_id);
        } else if (action == "remove" || action == "reactivate") {
            const auto employee_id = std::stoll(std::string(request->get_or("employee_id", "")));
            if (action == "remove")
                co_await repo.remove_employee(actor, employee_id);
            else
                co_await repo.restore_employee(actor, employee_id);
        } else {
            throw std::invalid_argument("unknown employee action");
        }

        const auto data             = co_await repo.get_employee_admin_data(actor);
        const auto requested_branch = std::string(request->get_or("branch_filter_id", ""));
        const auto branch_filter_id =
            requested_branch.empty() ? (data.branches.empty() ? 0LL : data.branches.front().id) : std::stoll(requested_branch);
        if (branch_filter_id < 0 ||
            (branch_filter_id > 0 && std::none_of(
                                         data.branches.begin(),
                                         data.branches.end(),
                                         [&](const ile::PriceBranch &available) { return available.id == branch_filter_id; }
                                     )))
            throw std::invalid_argument("select a valid branch filter");
        co_await c.HTML(
            ile::html::EmployeeManagementPartial(actor, ile::Branch{}, data, branch_filter_id, "Employee changes saved.")
        );
    });

    engine.GET("/ws/dashboard", session, [&](brb::Context &c) -> brb::awaitable<void> {
        if (!brb::ws::is_upgrade(c.parser_empty().get())) {
            c.res().result(brb::status::bad_request);
            co_return;
        }

        auto ws = std::make_shared<brb::ws_stream>(std::move(*c.stream));
        co_await ws->async_accept(c.parser_empty().get());

        engine.add(ws);
        cpx::defer cleanup = [&]() { engine.remove(ws); };

        auto &e = c.get<ile::Employee>("employee");

        const auto data = co_await repo.get_dashboard_data(e);

        switch (e.role) {
        case ile::Role::BranchStaff:
            co_await ws->async_write(brb::buffer(ile::html::MyTransactions(data.transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::MyPurchases(data.purchases_today, data.purchase_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::MySales(data.sales_today, data.sale_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::MyQueue(data.pending_transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::TransactionActivity(data.transaction_activity)));
            break;
        case ile::Role::BranchLeader:
            co_await ws->async_write(brb::buffer(ile::html::TotalTransactions(data.transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::SaleSummary(data.sales_today, data.sale_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::PendingTransactions(data.pending_transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::TransactionActivity(data.transaction_activity)));
            break;
        case ile::Role::Management:
        case ile::Role::HR:
            co_await ws->async_write(brb::buffer(ile::html::TotalTransactions(data.transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::ActiveBranches(data.active_branches, data.total_branches)));
            co_await ws->async_write(brb::buffer(ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::SaleSummary(data.sales_today, data.sale_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::PendingTransactions(data.pending_transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::TransactionActivity(data.transaction_activity)));
            break;
        }

        while (!engine.is_stopped()) {
            brb::flat_buffer buf;
            try {
                co_await ws->async_read(buf);
            } catch (const boost::system::system_error &) {
                break;
            }

            // TODO
        }
    });

    engine.POST("/api/upload/image", form_multipart, [&](brb::Context &c) -> brb::awaitable<void> {
        brb::multipart::Reader r(c);

        std::string ret = "uploaded";
        while (true) {
            auto opart = co_await r.next();
            if (!opart.has_value()) {
                ret = "no image specified";
                break;
            }

            auto &part = *opart;

            auto [_, name, _] = part.disposition();
            if (name != "face") {
                continue;
            }

            std::string filename = boost::uuids::to_string(boost::uuids::random_generator()());
            std::string file_ext(brb::file_extension(part.headers[brb::field::content_type]));

            // move the file to designated file
            auto _ = part.body_file("static/images/" + filename + "." + file_ext);
            break;
        }

        co_await c.HTML(ret); // TODO: wrap in hx-partial
    });

    engine.POST("/api/face/similarity", form_multipart, session, [&](brb::Context &c) -> brb::awaitable<void> {
        brb::multipart::Reader r(c);

        std::string ret = "uploaded";
        while (true) {
            auto opart = co_await r.next();
            if (!opart.has_value()) {
                ret = "no face specified";
                co_return;
            }

            auto &part = *opart;

            auto [type, name, filename] = part.disposition();
            if (name != "face") {
                continue;
            }

            // get body as string
            auto _ = part.body_string();
            // auto &employee = c.get<ile::Employee>("employee");
            // NOTE: we will do this later
            break;
        }

        co_await c.HTML(ret); // TODO: wrap in hx-partial
    });

    // TODO: other pages

    const auto run_opts = brb::Engine::run_opts{
        .host                 = "0.0.0.0",
        .port                 = 7004,
        .cancellation_signals = {SIGINT, SIGTERM},
    };
    boost::asio::co_spawn(io, engine.run(run_opts), boost::asio::detached);

    io.run();
}
