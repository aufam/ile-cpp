# ILE Infrastructure Design Notes

This document describes a production-ready persistence and workflow design for the ILE demo. It is a **design proposal**, not an implemented database or HTTP server. The current application is C++/Mup-rendered HTMX markup with relative placeholder request paths; there is no JavaScript application state or persistence layer. See `demo/API_CONTRACT.md` for the frontend request/response contracts.

## Static assets in this repository

- `static/htmx.min.js` is the locally served HTMX 4.0.1 core library. It parses the `hx-*` attributes emitted by the C++ renderers, issues relative requests, and swaps response HTML into the declared target.
- `static/hx-ws.min.js` is the HTMX WebSocket extension. It reads `hx-ws:connect`, `hx-ws:send`, `hx-target`, and `hx-swap`; opens a WebSocket, queues outbound form messages while connecting, swaps incoming HTML, and retries eligible close codes with backoff. The renderers use relative values such as `ws/branch/bandung-dago`. Branch Staff and Branch Leader shells include a connection point; Management shells omit it and expose refresh instead.
- `static/favicon.png` is the ILE brand mark used by the shell, login, and shared presentation.
- `static/images/*.svg` are local jewelry presentation assets. Each item has a product photo, detail view, and measurement/reference image. `PresentationGallery()` is shared by the employee and public presentation renderers so both destinations use the same relative asset paths.
- `static/images/map-bandung-network.png` is a local 3×3 OpenStreetMap tile mosaic at zoom 13. `Dashboard()` overlays check-in and branch coordinates from its `Stats` / `Branch` inputs and displays visible OpenStreetMap attribution. The browser does not request map tiles at runtime.
- `static/styles.css` is the existing application stylesheet and primary visual system. `static/index.html` is generated from `carton run > static/index.html`.

These assets are presentation dependencies only. HTMX and the WebSocket extension do not implement server authorization, database persistence, employee login, or actual cross-device synchronization.

## Core data model

Use PostgreSQL (or an equivalent relational database) for the authoritative application data. Store IDs as UUIDs, timestamps as `timestamptz`, monetary amounts as integer IDR, and weights in a fixed-precision numeric type.

### `branches`

| Column | Type | Notes |
|---|---|---|
| `id` | UUID PK | Stable branch identity |
| `code` | text UNIQUE | e.g. `BDG-DAGO` |
| `name` | text | Display name |
| `address` | text | Branch address |
| `timezone` | text | IANA timezone, e.g. `Asia/Jakarta` |
| `active` | boolean | Disable rather than reassign historical data |
| `created_at`, `updated_at` | timestamptz | Audit timestamps |

### `employees`

| Column | Type | Notes |
|---|---|---|
| `id` | UUID PK | Internal employee identity |
| `employee_code` | text UNIQUE | Human-readable login identifier |
| `display_name` | text | Employee name |
| `role` | enum | Exactly `Branch Staff`, `Branch Leader`, `Management` |
| `branch_id` | UUID FK nullable | Required for Staff and Leader; always NULL for Management |
| `status` | enum | `active`, `suspended`, `deleted` |
| `password_hash` | text | Salted password hash; never store plaintext |
| `created_at`, `updated_at`, `deleted_at` | timestamptz | Soft-delete audit trail |

Add a database constraint equivalent to: Management implies `branch_id IS NULL`; Branch Staff or Branch Leader implies `branch_id IS NOT NULL`. Only Management may create, transfer, or soft-delete Branch Staff/Leaders. A transfer updates `branch_id` and writes an immutable employee-assignment history row.

### `employee_branch_history`

`id`, `employee_id`, `old_branch_id`, `new_branch_id`, `changed_by`, `changed_at`, and an optional reason. Insert a row in the same transaction as the employee update. Keep prior assignment records for historical attendance and transaction interpretation.

### Product catalog and prices

`products` stores stable product definitions: `id`, `sku`, `name`, `product_type`, `category_id`, `purity`, `unit`, `active`, and timestamps. `product_images` stores `id`, `product_id`, `asset_path`, `kind` (`product`, `detail`, `measurement`), `alt_text`, `sort_order`, and `active`. Do not put image arrays into price rows.

`price_categories` contains extensible categories such as `purchase_gold_bar`, `purchase_jewelry`, `purchase_other_metal`, and `selling_material`. `branch_prices` contains:

- `id`, `branch_id`, `product_id`, `category_id`
- `amount_idr` BIGINT CHECK > 0
- `unit`, `effective_from`, `effective_until`
- `revision`, `updated_by`, `updated_at`

Use a unique constraint on `(branch_id, product_id, category_id, effective_from)` and indexes on `(branch_id, category_id, effective_until)`. Each branch has independent price rows. Never update a company-wide shared price row from a branch request.

`price_change_audit` is append-only and records branch, product, category, old/new amount, actor, timestamp, and reason. Update the active `branch_prices` row and append its audit row in one database transaction. Management comparison queries must be read-only across branches; a Branch Leader update must include and enforce their session branch in the same transaction.

### Attendance

`attendance_records` stores one employee’s scheduled shift per work date: `id`, `employee_id`, `branch_id_at_time`, `work_date`, `scheduled_start`, `scheduled_end`, `check_in_at`, `check_out_at`, `status`, `note`, `created_at`, `updated_at`, and `updated_by`. Add a unique constraint on `(employee_id, work_date, shift_number)` and indexes on `(branch_id_at_time, work_date)` and `(employee_id, work_date)`.

`attendance_events` is append-only: check-in, check-out, correction, approval, and note changes each record actor, timestamp, source/device, and sanitized location metadata if location collection is enabled. Do not use current branch assignment to rewrite historical branch attribution.

Absence is not inferred from a missing row alone. Build daily calendars by joining scheduled shifts to attendance records:

- `present` / `late`: valid check-in exists; green check in the calendar.
- `absent`: scheduled shift elapsed and there is no approved leave or check-in; red cross.
- `leave` / `holiday` / `not_scheduled`: separate states, not absence.
- Future or unscheduled dates: no attendance result, visually distinct from absent.

Management filters by branch, employee, and one of the three roles. Branch Leaders can filter only their own record and Branch Staff at their assigned branch. Branch Staff can query only their own employee ID.

### Performance

Use source transaction and attendance facts as the authority. `employee_performance_daily` may be a rebuildable aggregate keyed by `(employee_id, branch_id_at_time, work_date)` with transaction count, transaction value, attendance outcome, and score inputs. Monthly APIs aggregate that table for a requested month. Do not persist a client-provided score as authoritative.

Apply the same row-level access policy as attendance: Staff self only; Leader self plus Staff at the Leader’s branch; Management company-wide, including Management records. Enforce scope in SQL predicates and test it independently of UI filters.

### Transactions and operational queue

`transactions` should contain `id`, `transaction_code`, `branch_id`, `created_by`, `customer_id`, `type`, `status`, `currency`, `total_idr`, `created_at`, and `updated_at`. `transaction_items` references a product and stores the measured weight, purity, unit price/revision, and line total at the moment of sale. Keep a price snapshot; later catalog edits must not change historical transactions.

`queue_tickets` references a branch and transaction/customer; store assigned employee, queue number, status, enqueue/start/complete timestamps, and audit metadata.

## Authorization boundaries

Resolve the employee identity and role from a server-side session. Never accept `role`, `employeeId`, or `branchId` from the client as proof of permission.

| Role | Data predicate |
|---|---|
| Branch Staff | `employee_id = session.employee_id`; branch operations also require `branch_id = session.branch_id` |
| Branch Leader | Own rows OR rows where `role = 'Branch Staff' AND branch_id = session.branch_id`; never other branch prices/employees |
| Management | Company-wide rows, including Management attendance/performance; branch selection is allowed |

Where possible, add PostgreSQL row-level security policies as defense in depth. Service methods must still enforce these predicates and return `403` rather than silently widening a query. Create/transfer/delete employee and price update operations must be checked and audited inside a transaction.

## State machines

### Attendance record

```text
scheduled -> checked_in -> checked_out
scheduled -> leave_approved
scheduled -> absent (only after shift end and reconciliation)
checked_in -> corrected (audited correction; not destructive rewrite)
```

Validate check-in before check-out, prohibit duplicate check-in for the same shift, and preserve each change in `attendance_events`. Corrections require an authorized actor and a reason. Calendar “no schedule” is not a state transition to absence.

### Transaction

```text
draft -> pending_review -> processing -> completed
draft -> cancelled
pending_review -> rejected
pending_review -> cancelled
processing -> cancelled (authorized reversal only)
```

Terminal states are `completed`, `rejected`, and `cancelled`. Every transition writes a transaction event and is validated against the current state with optimistic locking (`revision` or `updated_at`). Completed transactions are reversed by a compensating record, not deletion.

### Price revision

```text
draft -> scheduled/effective -> superseded
draft -> rejected
```

The frontend exposes branch-local price update forms. A future service should retain immutable revisions, effective times, actor identity, and approval rules in a transaction.

### Voice recording

```text
stopped -> recording -> paused -> recording -> stopped
recording -> stopped
paused -> stopped
```

Elapsed time increases only while recording. Pause and stop must stop transcription generation. Stop finalizes the transcript and closes the recording session. Production must not store raw audio by default; record explicit consent and retention rules before adding real audio capture. The current HTMX-only frontend declares these transitions but has no running recording service.

### Presentation gallery

Gallery selection is request-driven page state:

```text
product selected -> image index 0
image next/previous -> index wraps within that product's images
product changed -> reset image index to 0
```

Shared presentations should resolve a signed, read-only share token and return the same product/image records and branch price snapshot as the employee presentation. Public sharing must not expose employee records, internal notes, or management-only data.

## Persistence and deployment notes

The current static frontend does not persist role selection, branch price copies, audit entries, or recording state. HTMX paths are contracts for a future service. Branch Staff and Branch Leaders have a relative WebSocket connection point; Management uses explicit refresh and must not open a WebSocket connection.

For production, implement sessions, role checks, state transitions, and persistence on the server. Use HTTPS/WSS, CSRF protection, input validation, audit retention, backups, and explicit authorization tests. Do not treat HTMX attributes or hidden controls as authorization.

## Concrete PostgreSQL starting schema

The following DDL is a concrete starting point, not a migration already applied to this repository. Production migrations should add organization-specific constraints and retention policies.

```sql
CREATE EXTENSION IF NOT EXISTS btree_gist;

CREATE TYPE ile_role AS ENUM ('Branch Staff', 'Branch Leader', 'Management');
CREATE TYPE employee_status AS ENUM ('active', 'suspended', 'deleted');
CREATE TYPE attendance_status AS ENUM ('scheduled', 'present', 'late', 'absent', 'leave', 'holiday');
CREATE TYPE transaction_status AS ENUM
  ('draft', 'pending_review', 'processing', 'completed', 'rejected', 'cancelled');
CREATE TYPE recording_status AS ENUM ('stopped', 'recording', 'paused', 'finalized');
CREATE TYPE price_revision_status AS ENUM ('draft', 'effective', 'superseded', 'rejected');

CREATE TABLE branches (
  id UUID PRIMARY KEY,
  code TEXT NOT NULL UNIQUE,
  name TEXT NOT NULL,
  address TEXT NOT NULL,
  timezone TEXT NOT NULL DEFAULT 'Asia/Jakarta',
  active BOOLEAN NOT NULL DEFAULT TRUE,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE employees (
  id UUID PRIMARY KEY,
  employee_code TEXT NOT NULL UNIQUE,
  display_name TEXT NOT NULL,
  role ile_role NOT NULL,
  branch_id UUID REFERENCES branches(id),
  status employee_status NOT NULL DEFAULT 'active',
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  deleted_at TIMESTAMPTZ,
  CHECK (
    (role = 'Management' AND branch_id IS NULL) OR
    (role IN ('Branch Staff', 'Branch Leader') AND branch_id IS NOT NULL)
  )
);
CREATE INDEX employees_branch_role_idx ON employees(branch_id, role) WHERE status = 'active';

CREATE TABLE employee_credentials (
  employee_id UUID PRIMARY KEY REFERENCES employees(id),
  password_hash TEXT NOT NULL,
  password_updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE employee_sessions (
  id UUID PRIMARY KEY,
  employee_id UUID NOT NULL REFERENCES employees(id),
  session_token_hash BYTEA NOT NULL UNIQUE,
  expires_at TIMESTAMPTZ NOT NULL,
  revoked_at TIMESTAMPTZ,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX employee_sessions_active_idx ON employee_sessions(employee_id, expires_at)
  WHERE revoked_at IS NULL;

CREATE TABLE employee_branch_history (
  id UUID PRIMARY KEY,
  employee_id UUID NOT NULL REFERENCES employees(id),
  old_branch_id UUID REFERENCES branches(id),
  new_branch_id UUID NOT NULL REFERENCES branches(id),
  changed_by UUID NOT NULL REFERENCES employees(id),
  reason TEXT NOT NULL,
  changed_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX employee_branch_history_employee_idx
  ON employee_branch_history(employee_id, changed_at DESC);

CREATE TABLE product_categories (
  id UUID PRIMARY KEY,
  code TEXT NOT NULL UNIQUE,
  display_name TEXT NOT NULL,
  direction TEXT NOT NULL CHECK (direction IN ('purchase', 'selling')),
  active BOOLEAN NOT NULL DEFAULT TRUE
);

CREATE TABLE products (
  id UUID PRIMARY KEY,
  sku TEXT NOT NULL UNIQUE,
  name TEXT NOT NULL,
  category_id UUID NOT NULL REFERENCES product_categories(id),
  purity TEXT,
  unit TEXT NOT NULL,
  information TEXT NOT NULL DEFAULT '',
  active BOOLEAN NOT NULL DEFAULT TRUE,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX products_category_active_idx ON products(category_id, name) WHERE active;

CREATE TABLE product_images (
  id UUID PRIMARY KEY,
  product_id UUID NOT NULL REFERENCES products(id),
  asset_path TEXT NOT NULL,
  kind TEXT NOT NULL CHECK (kind IN ('product', 'detail', 'measurement')),
  alt_text TEXT NOT NULL,
  sort_order INTEGER NOT NULL DEFAULT 0,
  active BOOLEAN NOT NULL DEFAULT TRUE,
  UNIQUE(product_id, sort_order)
);

CREATE TABLE branch_prices (
  id UUID PRIMARY KEY,
  branch_id UUID NOT NULL REFERENCES branches(id),
  product_id UUID NOT NULL REFERENCES products(id),
  amount_idr BIGINT NOT NULL CHECK (amount_idr > 0),
  unit TEXT NOT NULL,
  status price_revision_status NOT NULL DEFAULT 'effective',
  revision INTEGER NOT NULL DEFAULT 1 CHECK (revision > 0),
  effective_from TIMESTAMPTZ NOT NULL DEFAULT now(),
  effective_until TIMESTAMPTZ,
  updated_by UUID NOT NULL REFERENCES employees(id),
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  CHECK (effective_until IS NULL OR effective_until > effective_from),
  EXCLUDE USING gist (
    branch_id WITH =,
    product_id WITH =,
    tstzrange(effective_from, effective_until, '[)') WITH &&
  ) WHERE (status = 'effective')
);
CREATE INDEX branch_prices_lookup_idx
  ON branch_prices(branch_id, product_id, effective_from DESC)
  WHERE status = 'effective';

CREATE TABLE price_change_audit (
  id UUID PRIMARY KEY,
  branch_price_id UUID NOT NULL REFERENCES branch_prices(id),
  branch_id UUID NOT NULL REFERENCES branches(id),
  product_id UUID NOT NULL REFERENCES products(id),
  old_amount_idr BIGINT NOT NULL CHECK (old_amount_idr > 0),
  new_amount_idr BIGINT NOT NULL CHECK (new_amount_idr > 0),
  revision INTEGER NOT NULL,
  changed_by UUID NOT NULL REFERENCES employees(id),
  reason TEXT NOT NULL,
  changed_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX price_audit_branch_idx ON price_change_audit(branch_id, changed_at DESC);

CREATE TABLE attendance_records (
  id UUID PRIMARY KEY,
  employee_id UUID NOT NULL REFERENCES employees(id),
  branch_id_at_time UUID NOT NULL REFERENCES branches(id),
  work_date DATE NOT NULL,
  shift_number SMALLINT NOT NULL DEFAULT 1,
  scheduled_start TIMESTAMPTZ NOT NULL,
  scheduled_end TIMESTAMPTZ NOT NULL,
  checked_in_at TIMESTAMPTZ,
  checked_out_at TIMESTAMPTZ,
  status attendance_status NOT NULL DEFAULT 'scheduled',
  note TEXT NOT NULL DEFAULT '',
  revision INTEGER NOT NULL DEFAULT 1,
  updated_by UUID REFERENCES employees(id),
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  UNIQUE(employee_id, work_date, shift_number),
  CHECK (scheduled_end > scheduled_start),
  CHECK (checked_out_at IS NULL OR checked_in_at IS NOT NULL),
  CHECK (checked_out_at IS NULL OR checked_out_at >= checked_in_at)
);
CREATE INDEX attendance_branch_date_idx ON attendance_records(branch_id_at_time, work_date);
CREATE INDEX attendance_employee_date_idx ON attendance_records(employee_id, work_date DESC);

CREATE TABLE attendance_events (
  id UUID PRIMARY KEY,
  attendance_record_id UUID NOT NULL REFERENCES attendance_records(id),
  event_type TEXT NOT NULL CHECK
    (event_type IN ('check_in', 'check_out', 'note_added', 'corrected', 'leave_approved')),
  actor_id UUID NOT NULL REFERENCES employees(id),
  occurred_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  note TEXT NOT NULL DEFAULT '',
  location_lat NUMERIC(9,6),
  location_lon NUMERIC(9,6),
  device_label TEXT NOT NULL DEFAULT ''
);
CREATE INDEX attendance_events_record_time_idx
  ON attendance_events(attendance_record_id, occurred_at);

CREATE TABLE transactions (
  id UUID PRIMARY KEY,
  transaction_code TEXT NOT NULL UNIQUE,
  branch_id UUID NOT NULL REFERENCES branches(id),
  created_by UUID NOT NULL REFERENCES employees(id),
  customer_name TEXT NOT NULL,
  transaction_type TEXT NOT NULL,
  status transaction_status NOT NULL DEFAULT 'draft',
  currency CHAR(3) NOT NULL DEFAULT 'IDR',
  total_idr BIGINT NOT NULL DEFAULT 0 CHECK (total_idr >= 0),
  revision INTEGER NOT NULL DEFAULT 1,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX transactions_branch_created_idx ON transactions(branch_id, created_at DESC);

CREATE TABLE transaction_items (
  id UUID PRIMARY KEY,
  transaction_id UUID NOT NULL REFERENCES transactions(id),
  product_id UUID NOT NULL REFERENCES products(id),
  weight_grams NUMERIC(10,3) NOT NULL CHECK (weight_grams > 0),
  purity TEXT,
  unit_price_idr BIGINT NOT NULL CHECK (unit_price_idr > 0),
  price_revision INTEGER NOT NULL,
  line_total_idr BIGINT NOT NULL CHECK (line_total_idr >= 0)
);
CREATE INDEX transaction_items_transaction_idx ON transaction_items(transaction_id);

CREATE TABLE transaction_events (
  id UUID PRIMARY KEY,
  transaction_id UUID NOT NULL REFERENCES transactions(id),
  from_status transaction_status,
  to_status transaction_status NOT NULL,
  actor_id UUID NOT NULL REFERENCES employees(id),
  revision INTEGER NOT NULL,
  note TEXT NOT NULL DEFAULT '',
  occurred_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX transaction_events_history_idx ON transaction_events(transaction_id, occurred_at);

CREATE TABLE queue_tickets (
  id UUID PRIMARY KEY,
  branch_id UUID NOT NULL REFERENCES branches(id),
  transaction_id UUID REFERENCES transactions(id),
  queue_number TEXT NOT NULL,
  customer_name TEXT NOT NULL,
  assigned_employee_id UUID REFERENCES employees(id),
  status TEXT NOT NULL CHECK (status IN ('waiting', 'processing', 'completed', 'cancelled')),
  enqueued_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  started_at TIMESTAMPTZ,
  completed_at TIMESTAMPTZ,
  UNIQUE(branch_id, queue_number)
);
CREATE INDEX queue_branch_status_time_idx ON queue_tickets(branch_id, status, enqueued_at);

CREATE TABLE employee_performance_daily (
  employee_id UUID NOT NULL REFERENCES employees(id),
  branch_id_at_time UUID REFERENCES branches(id),
  work_date DATE NOT NULL,
  transaction_count INTEGER NOT NULL DEFAULT 0 CHECK (transaction_count >= 0),
  transaction_value_idr BIGINT NOT NULL DEFAULT 0 CHECK (transaction_value_idr >= 0),
  attendance_status attendance_status,
  score_inputs JSONB NOT NULL DEFAULT '{}',
  PRIMARY KEY(employee_id, work_date)
);
CREATE INDEX performance_branch_date_idx
  ON employee_performance_daily(branch_id_at_time, work_date DESC);

CREATE TABLE recording_sessions (
  id UUID PRIMARY KEY,
  employee_id UUID NOT NULL REFERENCES employees(id),
  branch_id UUID NOT NULL REFERENCES branches(id),
  status recording_status NOT NULL DEFAULT 'stopped',
  started_at TIMESTAMPTZ,
  paused_at TIMESTAMPTZ,
  stopped_at TIMESTAMPTZ,
  elapsed_seconds INTEGER NOT NULL DEFAULT 0 CHECK (elapsed_seconds >= 0),
  revision INTEGER NOT NULL DEFAULT 1,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX recording_employee_recent_idx ON recording_sessions(employee_id, created_at DESC);

CREATE TABLE recording_transcript_segments (
  id UUID PRIMARY KEY,
  recording_session_id UUID NOT NULL REFERENCES recording_sessions(id),
  sequence_number INTEGER NOT NULL,
  text TEXT NOT NULL CHECK (length(text) <= 500),
  recognized_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  UNIQUE(recording_session_id, sequence_number)
);

CREATE TABLE presentation_share_tokens (
  id UUID PRIMARY KEY,
  token_hash BYTEA NOT NULL UNIQUE,
  branch_id UUID NOT NULL REFERENCES branches(id),
  created_by UUID NOT NULL REFERENCES employees(id),
  expires_at TIMESTAMPTZ,
  revoked_at TIMESTAMPTZ,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX presentation_tokens_active_idx ON presentation_share_tokens(expires_at)
  WHERE revoked_at IS NULL;
```

Use append-only event/audit tables for attendance corrections, transaction transitions, price revisions, and employee transfers. Queries must use `branch_id_at_time` for historical records so transferring an employee does not rewrite prior branch attribution.

## C++ domain types and transition functions

Use enums to make illegal states explicit. Keep request DTOs separate from persisted entities, and put transition/authorization functions in service code rather than in HTML renderers.

```cpp
#include <chrono>
#include <expected>
#include <optional>
#include <string>
#include <vector>

enum class Role {
    BranchStaff,
    BranchLeader,
    Management
};

struct Principal {
    std::string employeeId;
    Role role;
    std::optional<std::string> branchId; // required for Staff/Leader; empty for Management
};

struct Employee {
    std::string id;
    std::string displayName;
    Role role;
    std::optional<std::string> branchId;
};

enum class AttendanceState {
    Scheduled,
    CheckedIn,
    CheckedOut,
    LeaveApproved,
    Absent
};

enum class AttendanceEventType {
    CheckIn,
    CheckOut,
    NoteAdded,
    Corrected,
    LeaveApproved
};

struct AttendanceEvent {
    std::string id;
    AttendanceEventType type;
    std::string actorId;
    std::chrono::system_clock::time_point occurredAt;
    std::string note;
};

struct AttendanceRecord {
    std::string id;
    std::string employeeId;
    std::string branchIdAtTime;
    std::chrono::year_month_day workDate;
    AttendanceState state;
    std::optional<std::chrono::system_clock::time_point> checkedInAt;
    std::optional<std::chrono::system_clock::time_point> checkedOutAt;
    std::string note;
    unsigned revision;
    std::vector<AttendanceEvent> events;
};

enum class TransactionState {
    Draft,
    PendingReview,
    Processing,
    Completed,
    Rejected,
    Cancelled
};

struct TransactionRecord {
    std::string id;
    std::string branchId;
    std::string createdBy;
    TransactionState state;
    long long totalIdr;
    unsigned revision;
};

enum class RecordingState {
    Stopped,
    Recording,
    Paused,
    Finalized
};

struct TranscriptSegment {
    unsigned sequence;
    std::string text;
    std::chrono::system_clock::time_point recognizedAt;
};

struct RecordingSession {
    std::string id;
    std::string employeeId;
    std::string branchId;
    RecordingState state;
    std::chrono::seconds elapsed;
    unsigned revision;
    std::vector<TranscriptSegment> recentTranscript; // retain a short bounded window
};

enum class PriceRevisionState {
    Draft,
    Effective,
    Superseded,
    Rejected
};

struct BranchPrice {
    std::string branchId;
    std::string productId;
    std::string categoryId;
    long long amountIdr;
    std::string unit;
    PriceRevisionState state;
    unsigned revision;
    std::string updatedBy;
    std::chrono::system_clock::time_point updatedAt;
};

enum class DomainError {
    Forbidden,
    InvalidTransition,
    InvalidInput,
    NotFound,
    StaleRevision
};

bool CanUpdatePrice(const Principal &viewer, const std::string &branchId);
bool CanViewEmployee(const Principal &viewer, const Employee &target);
std::expected<AttendanceRecord, DomainError>
ApplyAttendanceEvent(const Principal &actor, const AttendanceRecord &current, AttendanceEvent event);
std::expected<TransactionRecord, DomainError>
TransitionTransaction(const Principal &actor, const TransactionRecord &current,
                      TransactionState next, unsigned expectedRevision);
std::expected<RecordingSession, DomainError>
TransitionRecording(const Principal &actor, const RecordingSession &current,
                    RecordingState next, unsigned expectedRevision);
std::expected<BranchPrice, DomainError>
TransitionPrice(const Principal &actor, const BranchPrice &current,
                long long newAmountIdr, unsigned expectedRevision);
```

`ApplyAttendanceEvent`, `TransitionTransaction`, and `TransitionRecording` should be pure transition validators over the current aggregate plus a command. The service then saves the new aggregate and event row atomically. Reject stale revisions, unauthorized actors, duplicate check-ins, checkout-before-check-in, invalid transaction edges, and transcript updates while paused/stopped. A recording state transition should increment its revision; transcript ticks should only be accepted while `Recording`.

Never encode the current user, branch, or role as a global C++ variable. Resolve a `Principal` from a server-validated session and pass it explicitly to authorization/service methods.
