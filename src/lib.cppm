module;

#include <string>
#include <vector>
#include <unordered_map>

export module ile;


/*
 * employees, branches, and browser sessions
 */

export enum class Role : long long { BranchStaff, BranchLeader, Management, HR };

export struct Employee {
    long long   id;
    std::string nik; // nomor induk kantor
    std::string name;
    std::string password;
    std::string face_embedding;
    Role        role;
    long long   branch_id; // 0=management or hr
    long long   salary;
};

export struct Branch {
    long long   id;
    std::string name;
    long long   leader_id;
    double      latitude;
    double      longitude;
};

export enum class Page : long long { Dashboard, Transaction, Attendance, Calender }; // TODO

export struct Session {
    long long   id;
    std::string session_id;
    long long   employee_id;
    Page        last_page;
};


/*
 * Items
 */

export enum class ItemType : long long { Gold, Silver, Platinum, Palladium, Rhodium, Iridium, Ruthenium, Tantalum };
export enum class ItemCategory : long long { GoldBar, GoldJewelry, Ingot, High, Low, Standard };
export enum class WeightUnit : long long { Gram, Kilogram };

export struct Item {
    long long    id;
    ItemType     type;
    ItemCategory category;
    std::string  name;
    std::string  variant;
    double       purity;
    WeightUnit   unit;
    std::string  description;
};

export struct Price {
    long long id;
    long long item_id;
    long long price;
};

export struct PriceList {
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

export enum class TransactionType : long long {
    Purchase, // ILE buys precious items from customer
    Sale      // ILE sells precious items to customer
};
export enum class TransactionStatus : long long { Draft, Pending, Completed, Cancelled };
export enum class PaymentMethod : long long { Cash, BankTransfer, Other };
export enum class PaymentStatus : long long { Unpaid, PartiallyPaid, Paid };
export enum class ItemCondition : long long { Standard, Good, Excellent, Damaged, Incomplete };

export struct Payment {
    long long     id;
    PaymentMethod method;
    long long     amount;
};

export struct TransactionItem {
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

export struct Transaction {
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

export enum class AttendanceType : long long { CheckIn, CheckOut };

export struct Attendance {
    long long      id;
    AttendanceType type;
    long long      employee_id;
    std::string    date;
    std::string    time;
    double         latitude;
    double         longitude;
};


/*
 * Stats
 */
export struct Stats {
    long long successful_transactions_count;
    long long pending_transaction_count;

    std::string successful_transaction_value; // formatted in rupiah, may be personal staff
    std::string total_transaction_value;      // formatted in rupiah, for a branch or total
    std::string transaction_value_change;     // compared to yesterday,
    std::string staff_attendance_rate;        // formatted in percent

    std::vector<Transaction> transactions; // newest first
    std::vector<Attendance>  attendances;
    std::vector<Employee>    employees;
    std::vector<Branch>      branches;
};


export struct Cache {
    std::unordered_map<long long, Employee>        employees;
    std::unordered_map<long long, Branch>          branches;
    std::unordered_map<long long, Session>         sessions;
    std::unordered_map<long long, Item>            items;
    std::unordered_map<long long, Price>           prices;
    std::unordered_map<long long, PriceList>       price_lists;
    std::unordered_map<long long, Payment>         payment;
    std::unordered_map<long long, Transaction>     transactions;
    std::unordered_map<long long, TransactionItem> transaction_items;
    std::unordered_map<long long, Attendance>      attendances;
};

export struct Dashboard {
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
};
