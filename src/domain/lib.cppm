module;

#include <string>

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


    /*
     * Transactions
     */

    enum class TransactionType : long long {
        Purchase, // ILE buys precious items from customer
        Sale      // ILE sells precious items to customer
    };
    enum class TransactionStatus : long long { Draft, Pending, Completed, Cancelled };
    enum class PaymentMethod : long long { Cash, BankTransfer, Other };
    enum class PaymentStatus : long long { Unpaid, PartiallyPaid, Paid };
    enum class ItemCondition : long long { Standard, Good, Excellent, Damaged, Incomplete };


    /*
     * Attendance
     */

    enum class AttendanceType : long long { CheckIn, CheckOut };
} // namespace ile
