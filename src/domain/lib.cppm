module;

#include <string>
#include <vector>

export module ile:domain;

export namespace ile {
    /*
     * employees, branches, and browser sessions
     */

    enum class Role : long long { BranchStaff, BranchLeader, Management, HR };

    struct Employee {
        std::string nik; // nomor induk kantor
        std::string name;
        Role        role;
        long long   branch_id; // 0=management or hr
    };

    struct Branch {
        std::string name;
        long long   leader_id;
        double      latitude;
        double      longitude;
        std::string map;
    };

    enum class Page : long long {
        Dashboard,
        Transactions,
        Queue,
        Attendance,
        Calendar,
        Performance,
        Employees,
        Prices,
        Notifications,
        Branches,
        Presentation,
    }; // TODO

    std::string to_string(Page page) {
        std::string route;

        switch (page) {
        case Page::Dashboard: route = "dashboard"; break;
        case Page::Transactions: route = "transactions"; break;
        case Page::Queue: route = "queue"; break;
        case Page::Attendance: route = "attendance"; break;
        case Page::Calendar: route = "calendar"; break;
        case Page::Performance: route = "performance"; break;
        case Page::Employees: route = "employees"; break;
        case Page::Prices: route = "prices"; break;
        case Page::Notifications: route = "notifications"; break;
        case Page::Branches: route = "branches"; break;
        case Page::Presentation: route = "presentation"; break;
        }

        return route;
    }

    struct Session {
        long long   id;
        std::string session_id;
        long long   employee_id;
        Page        last_page;
    };


    /*
     * Items
     */

    enum class ItemType : long long { Gold, Silver, Platinum, Palladium, Rhodium, Iridium, Ruthenium, Tantalum };
    enum class ItemCategory : long long { GoldBar, GoldJewelry, Ingot, High, Low, Standard };
    enum class WeightUnit : long long { Gram, Kilogram };

    struct PriceBranch {
        long long   id;
        std::string name;
    };

    struct ManagedEmployee {
        long long   id;
        std::string nik;
        std::string name;
        Role        role;
        long long   branch_id;
        std::string branch_name;
        long long   salary;
        bool        active;
    };

    struct EmployeeChange {
        std::string action;
        std::string actor_name;
        std::string employee_name;
        std::string employee_nik;
        std::string details;
        std::string created_at;
    };

    struct EmployeeAdminData {
        std::vector<PriceBranch>     branches;
        std::vector<ManagedEmployee> employees;
        std::vector<EmployeeChange>  recent_changes;
    };

    struct PriceListItem {
        long long   item_id;
        std::string name;
        std::string variant;
        double      purity;
        WeightUnit  unit;
        long long   price;
    };

    struct BranchPriceList {
        long long                  id;
        long long                  branch_id;
        std::string                branch_name;
        std::string                effective_date;
        std::string                created_at;
        std::string                created_by;
        std::vector<PriceListItem> items;
    };

    struct PriceUpdate {
        long long item_id;
        long long price;
    };


    /*
     * Transactions
     */

    enum class TransactionType : long long {
        Purchase, // ILE buys precious items from customer
        Sale      // ILE sells precious items to customer
    };
    enum class TransactionStatus : long long { Draft, InProgress, Completed, Cancelled };
    enum class PaymentMethod : long long { Cash, BankTransfer, Other };
    enum class PaymentStatus : long long { Unpaid, PartiallyPaid, Paid };
    enum class ItemCondition : long long { Standard, Good, Excellent, Damaged, Incomplete };
    enum class MeasurementPhotoKind : long long { Jewelry, Scale, Xrf };

    struct CatalogItem {
        long long   id;
        std::string name;
        std::string variant;
        double      purity;
    };

    struct TransactionListItem {
        long long         id;
        std::string       transaction_number;
        std::string       customer_name;
        std::string       customer_identifier;
        std::string       transaction_date;
        std::string       branch_name;
        std::string       appraiser_name;
        TransactionType   type;
        TransactionStatus status;
        long long         total;
        long long         item_count;
        long long         current_step;
        bool              expired;
        bool              is_today;
        bool              can_edit;
    };

    struct TransactionFilters {
        std::string date_from;
        std::string date_to;
        std::string appraiser;
        std::string customer_name;
        std::string item_name;
        long long   branch_id = 0;
        long long   type      = -1;
    };

    struct TransactionLineItem {
        long long     id;
        long long     item_id;
        std::string   name;
        std::string   variant;
        long long     weight_mg;
        double        purity;
        ItemCondition condition;
        long long     adjustment;
        long long     subtotal;
        std::string   appraisal_notes;
        std::string   jewelry_photo;
        std::string   scale_photo;
        std::string   xrf_photo;
    };

    struct TransactionRecord {
        long long                        id;
        long long                        customer_id;
        std::string                      customer_identifier;
        std::string                      customer_source;
        std::string                      customer_name;
        std::string                      transaction_number;
        std::string                      transaction_date;
        std::string                      branch_name;
        TransactionType                  type;
        TransactionStatus                status;
        long long                        subtotal;
        long long                        discount;
        long long                        total;
        long long                        paid_amount;
        PaymentStatus                    payment_status;
        long long                        current_step;
        std::string                      notes;
        std::vector<TransactionLineItem> items;
        bool                             is_today;
    };


    /*
     * Attendance
     */

    enum class AttendanceType : long long { CheckIn, CheckOut };
} // namespace ile
