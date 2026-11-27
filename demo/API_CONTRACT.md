# ILE HTMX Contract (Frontend Only)

## Scope

This repository currently renders the ILE demo with C++ and `mup::html`. The `hx-get`, `hx-post`, `hx-put`, and `hx-delete` attributes below are **relative frontend contracts** for a future server. There are no HTTP handlers, authentication service, database, mock API runtime, or persistence implementation in this C++ static renderer.

The rendered pages are not evidence that these requests succeed. An HTMX response should return an HTML fragment suitable for the declared `hx-target`/`hx-swap`. The service must derive the signed-in user and role from its session, not from client form fields. All paths are relative (for example, `demo/attendance/calendar`).

## Roles and access contract

Exactly three roles are used:

- `Branch Staff`: one branch; own attendance and performance; may present products; may not manage employees or prices.
- `Branch Leader`: one branch; own records plus Branch Staff in that branch; may present; may update only that branch's prices; may not register, transfer, or delete employees.
- `Management`: no single-branch restriction; company-wide employee, attendance, performance, branch, and price management; may register, transfer, and delete Branch Staff / Branch Leaders; is not a primary product presenter.

Every server implementation must enforce these boundaries in its query and mutation layer. Hiding buttons in HTML/CSS is not authorization.

## Page render routes

The corresponding C++ renderer is marked with a route comment, e.g. `// GET demo/attendance`.

| Relative route | Renderer | Intended response |
|---|---|---|
| `.` | `Index()` | Full ILE document |
| `demo/login` | `LoginPage()` | Login document fragment; fields are employee name/ID and password only |
| `demo/dashboard` | `Dashboard()` | Role-scoped overview |
| `demo/transactions` | `TransactionManagement()` | Branch/company transaction view |
| `demo/transactions/new` | `TransactionForm()` | New transaction form; available to Staff and Leader |
| `demo/attendance` | `AttendanceDashboard()` | Role-scoped attendance |
| `demo/attendance/calendar?month=YYYY-MM` | `AttendanceCalendar()` | Role-filtered monthly calendar |
| `demo/attendance/day/YYYY-MM-DD` | Calendar detail target | Check-in/out, status, notes and events for the selected day |
| `demo/attendance/face` | `FaceAttendance()` | Face-attendance presentation mock |
| `demo/performance` | `PerformanceDashboard()` | Role-scoped performance |
| `demo/queue` | `TransactionQueue()` | Branch queue |
| `demo/employees` | `EmployeeManagement()` | Role-scoped employee list |
| `demo/branches` | `BranchManagement()` | Assigned branch for Leader; all branches for Management |
| `demo/prices` | `PriceCatalog()` | Read-only branch price catalog |
| `demo/prices/manage` | `PriceManagement()` | Price editor for Leader's branch or Management-selected branch |
| `demo/presentation` | `ProductPresentation()` | Staff/Leader product presentation |
| `demo/presentation/share` | `PresentationShareLink()` | Relative shared-view link fragment |
| `demo/presentation/shared?token=...` | `SharedPresentation()` | Public, read-only product presentation |
| `demo/notifications` | `NotificationCenter()` | Notification list |
| `demo/notifications/panel` | `NotificationPanel()` | Notification panel fragment |

## Form and partial-update contracts

The following paths are present in HTMX markup as illustrative response contracts. Their handlers are not implemented here.

| Method + relative path | Intended request/response | Required authorization |
|---|---|---|
| `GET demo/session?userId=...` | Role/account switch response: return the shell with the server-derived role and scoped page | Server validates account/session; never trust the requested role |
| `POST demo/auth/login` | `{ identity, password }`; return shell on success or login fragment with an error | Validate credentials server-side |
| `POST demo/auth/logout` | Return login fragment and invalidate the session | Current session |
| `GET demo/refresh` | Refresh the current management view | Management only; no WebSocket |
| `GET demo/transactions?...` | Search/filter/paginate transaction fragment | Assigned branch for Staff/Leader; all branches for Management |
| `POST demo/transactions` | Create transaction and return next workflow fragment | Branch Staff and Branch Leader may create at their branch |
| `GET demo/transactions/{id}` | Transaction detail fragment | Verify record is in session scope |
| `POST demo/transactions/{id}/verify` | Verify a pending transaction | Apply branch and transaction-state rules |
| `GET demo/attendance?...` | Attendance rows/calendar fragment; filters may include month, employee, role, branch | Own / own-branch / company-wide per role |
| `GET demo/attendance/day/{date}` | Selected-day detail fragment | Same attendance scope as the calendar |
| `PATCH demo/attendance/note` | Save an authorized note and return updated detail | Apply server-side role and record-scope policy |
| `GET demo/performance?...` | Performance fragment for month/employee/role/branch filters | Own / own-branch / company-wide per role |
| `POST demo/employees` | Register Branch Staff or Branch Leader | Management only |
| `POST demo/employees/transfer` | Transfer employee to a valid branch | Management only |
| `DELETE demo/employees/{id}` | Delete/soft-delete Branch Staff or Branch Leader | Management only |
| `GET demo/prices?branchId=...` | Price catalog fragment for a branch | Staff/Leader assigned branch; Management any branch |
| `PUT demo/prices/{branchId}/{priceId}` | `{ price }`; save a branch-local price revision and audit actor/time | Leader's assigned branch only; Management any branch |
| `GET demo/presentation/product/{id}` | Switch product and reset image index | Branch Staff / Branch Leader |
| `GET demo/presentation/product/{id}/image?index=N` | Return the selected product gallery fragment | Branch Staff / Branch Leader |
| `GET demo/presentation/share` | Return a relative shared URL fragment | Branch Staff / Branch Leader |
| `GET demo/presentation/shared/product/{id}` / `GET demo/presentation/shared/product/{id}/image?index=N` | Change product or image in public shared gallery | Valid share token; no login |
| `GET demo/presentation/shared?token=...` | Public shared product fragment with the same images, measurement images and price snapshot | Public token validation; no employee data |
| `POST demo/recording/state` | `{ status: recording \| paused \| stopped }`; return controls and short transcript fragment | Branch Staff / Branch Leader |
| `POST demo/recording/tick` | `{ elapsedSeconds, recentTranscript }`; return bounded transcript/status fragment | Branch Staff / Branch Leader |
| `POST demo/queue/{id}/start` / `POST demo/queue/{id}/complete` | Return updated queue fragment | Assigned branch |
| `POST demo/notifications/{id}/read` | Return updated notification fragment | Session owner |

The shared-view contract currently displays a relative link; no QR encoder is included in this static C++ renderer. The HTMX WebSocket extension is included locally. Staff and Leaders receive a relative `hx-ws:connect="ws/branch/{branch-id}"` connection point. Management does not connect and uses the refresh contract instead. No WebSocket server or live synchronization is included.

## Data structures expected by the contract

- `Price`: `id`, `category`, `product`, `priceIdr`, `unit`, `information`, `branchId`, `updatedAt`, `updatedBy`.
- `Product`: `id`, `name`, `description`, `weight`, `purity`, `priceId`, ordered `images`.
- `Image`: relative `src`, `kind` (`product`, `detail`, `measurement`), `alt`.
- `Attendance`: `employeeId`, `branchIdAtTime`, `date`, `checkIn`, `checkOut`, `status`, `note`, optional `events`.
- `Performance`: `employeeId`, `branchIdAtTime`, `month`, `transactions`, `valueIdr`, `attendanceRate`, `score`.
- `Recording`: `status`, `elapsedSeconds`, and only a short `recentTranscript`; raw audio is not part of this demo.

The default price reference catalog is rendered in `src/PriceTable.cpp`. Values are initial mock/demo prices, not live market prices. Shared and employee presentation renderers use the same C++ gallery data and relative image assets.

## Error responses for a future server

Use an appropriate HTTP status and an HTML fragment that can be shown in the target:

- `401` unauthenticated; return the login fragment.
- `403` role/branch scope denied.
- `404` missing employee, branch, transaction, product, or share token.
- `409` invalid state transition or stale revision.
- `422` invalid price, role, branch assignment, date, or form value.

This contract is intentionally not a claim that these endpoints or response handlers exist. Implement and test the server before treating the calls as functional APIs.
