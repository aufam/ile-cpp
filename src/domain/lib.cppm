module;

#include <string>
#include <vector>
#include <unordered_map>

export module ile:domain;


/*
 * employees, branches, and browser sessions
 */

export namespace ile {
    enum class Role : long long { BranchStaff, BranchLeader, Management, HR };

    struct Employee {
        long long   id;
        std::string nik; // nomor induk kantor
        std::string name;
        std::string password;
        std::string face_embedding;
        Role        role;
        long long   branch_id; // 0=management or hr
        long long   salary;
    };

    struct Branch {
        long long   id;
        std::string name;
        long long   leader_id;
        double      latitude;
        double      longitude;
    };

    enum class Page : long long { Dashboard, Transaction, Attendance, Calender }; // TODO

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

    struct Item {
        long long    id;
        ItemType     type;
        ItemCategory category;
        std::string  name;
        std::string  variant;
        double       purity;
        WeightUnit   unit;
        std::string  description;
    };

    struct Price {
        long long id;
        long long item_id;
        long long price;
    };

    struct PriceList {
        long long         id;
        long long         branch_id;
        std::string       effective_date;
        std::string       created_at;
        long long         created_by;
        std::vector<Item> item_prices;
    };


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

    struct Payment {
        long long     id;
        PaymentMethod method;
        long long     amount;
    };

    struct TransactionItem {
        long long     id;
        long long     item_id;
        long long     price_id;
        std::string   name;
        std::string   variant;
        long long     weight_mg;
        ItemCondition condition;
        long long     adjustment;
        long long     subtotal;
    };

    struct Transaction {
        long long                    id;
        long long                    branch_id;
        long long                    employee_id;
        long long                    customer_id;
        std::string                  customer_name;
        TransactionType              type;
        TransactionStatus            status;
        std::string                  transaction_number;
        std::string                  transaction_date;
        long long                    subtotal;
        long long                    discount;
        long long                    total;
        long long                    paid_amount;
        PaymentStatus                payment_status;
        std::vector<TransactionItem> items;
        std::vector<Payment>         payments;
    };


    /*
     * Attendance
     */

    enum class AttendanceType : long long { CheckIn, CheckOut };

    struct Attendance {
        long long      id;
        AttendanceType type;
        long long      employee_id;
        std::string    date;
        std::string    time;
        double         latitude;
        double         longitude;
    };


    /*
     * Renderable
     */
    struct Dashboard {
        long long successful_transactions_count;
        long long pending_transaction_count;

        std::string successful_transaction_value; // formatted in rupiah, may be personal staff
        std::string total_transaction_value;      // formatted in rupiah, for a branch or total
        std::string transaction_value_change;     // compared to yesterday,
        std::string staff_attendance_rate;        // formatted in percent

        std::vector<long long> transactions; // newest first
        std::vector<long long> attendances;
        std::vector<long long> employees;
        std::vector<long long> branches;

        std::string render();
    };
} // namespace ile
