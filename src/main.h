#include <chrono>
#include <expected>
#include <optional>
#include <string>
#include <vector>

enum class Role { BranchStaff, BranchLeader, Management };

struct Principal {
    std::string                employeeId;
    Role                       role;
    std::optional<std::string> branchId; // required for Staff/Leader; empty for Management
};

struct Employee {
    std::string                id;
    std::string                displayName;
    Role                       role;
    std::optional<std::string> branchId;
};

enum class AttendanceState { Scheduled, CheckedIn, CheckedOut, LeaveApproved, Absent };

enum class AttendanceEventType { CheckIn, CheckOut, NoteAdded, Corrected, LeaveApproved };

struct AttendanceEvent {
    std::string                           id;
    AttendanceEventType                   type;
    std::string                           actorId;
    std::chrono::system_clock::time_point occurredAt;
    std::string                           note;
};

struct AttendanceRecord {
    std::string                                          id;
    std::string                                          employeeId;
    std::string                                          branchIdAtTime;
    std::chrono::year_month_day                          workDate;
    AttendanceState                                      state;
    std::optional<std::chrono::system_clock::time_point> checkedInAt;
    std::optional<std::chrono::system_clock::time_point> checkedOutAt;
    std::string                                          note;
    unsigned                                             revision;
    std::vector<AttendanceEvent>                         events;
};

enum class TransactionState { Draft, PendingReview, Processing, Completed, Rejected, Cancelled };

struct TransactionRecord {
    std::string      id;
    std::string      branchId;
    std::string      createdBy;
    TransactionState state;
    long long        totalIdr;
    unsigned         revision;
};

enum class RecordingState { Stopped, Recording, Paused, Finalized };

struct TranscriptSegment {
    unsigned                              sequence;
    std::string                           text;
    std::chrono::system_clock::time_point recognizedAt;
};

struct RecordingSession {
    std::string                    id;
    std::string                    employeeId;
    std::string                    branchId;
    RecordingState                 state;
    std::chrono::seconds           elapsed;
    unsigned                       revision;
    std::vector<TranscriptSegment> recentTranscript; // retain a short bounded window
};

enum class PriceRevisionState { Draft, Effective, Superseded, Rejected };

struct BranchPrice {
    std::string                           branchId;
    std::string                           productId;
    std::string                           categoryId;
    long long                             amountIdr;
    std::string                           unit;
    PriceRevisionState                    state;
    unsigned                              revision;
    std::string                           updatedBy;
    std::chrono::system_clock::time_point updatedAt;
};

enum class DomainError { Forbidden, InvalidTransition, InvalidInput, NotFound, StaleRevision };

bool CanUpdatePrice(const Principal &viewer, const std::string &branchId);

bool CanViewEmployee(const Principal &viewer, const Employee &target);

std::expected<AttendanceRecord, DomainError>
ApplyAttendanceEvent(const Principal &actor, const AttendanceRecord &current, AttendanceEvent event);

std::expected<TransactionRecord, DomainError>
TransitionTransaction(const Principal &actor, const TransactionRecord &current, TransactionState next, unsigned expectedRevision);

std::expected<RecordingSession, DomainError>
TransitionRecording(const Principal &actor, const RecordingSession &current, RecordingState next, unsigned expectedRevision);

std::expected<BranchPrice, DomainError>
TransitionPrice(const Principal &actor, const BranchPrice &current, long long newAmountIdr, unsigned expectedRevision);
