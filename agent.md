# Task: Rebuild ILE (I Love Emas) Application UI Using HTMX 4 and C++ Mup HTML Template Engine

## 1. Project Overview

The company name is **ILE (I Love Emas)**, NOT AURUM.

Build a complete, polished, interactive frontend demonstration of the ILE application. This application is intended for a client presentation, so the goal is to demonstrate the entire application experience, including its pages, navigation, components, interactions, and workflows.

**Important technology change:**

Replace the previous SolidJS implementation entirely with:

- C++ for rendering HTML.
- `mup::html` as the HTML template engine.
- HTMX 4.0.1 for declarative interactions and reactivity.
- HTMX WebSocket extension (`hx-ws`) for demonstrating real-time synchronization concepts.
- Existing `static/style.css` as the primary styling foundation.

This task is exclusively about generating the HTML/HTMX frontend.

Do NOT implement:
- SolidJS, React, Vue, or any other frontend framework.
- JavaScript application state.
- Backend implementation.
- HTTP API implementations.
- Database integration.
- Authentication infrastructure.
- Actual cross-device synchronization infrastructure.
- Global application state or state management systems.

The objective is to generate the complete HTMX markup for the entire application, including all pages, reusable components, interaction attributes, and intended real-time interaction patterns.

Do not confuse the absence of backend implementation with permission to omit frontend interactions. The markup should still communicate how the application is intended to behave.

---

## 2. Technology and HTML Generation

Use the C++ `mup::html` template engine.

The application should generate HTML through ordinary C++ functions returning `std::string`.

Example entry point:

```cpp
// src/Index.cpp

#include <mup/html.h>

std::string Index() {
    using namespace mup::html;

    return html<(lang = "en")>(
        head<>(
            meta<(charset = "utf-8")>,
            meta<(name_ = "viewport", content_ = "width=device-width, initial-scale=1")>,
            meta<(name_ = "htmx-config", R"(content='{"allowNestedOobSwaps": false}')")>,

            link_<(rel = "preconnect", href = "https://fonts.googleapis.com")>,
            link_<(rel = "preconnect", href = "https://fonts.gstatic.com", crossorigin)>,

            link_<(
                rel = "stylesheet",
                href = "https://fonts.googleapis.com/"
                       "css2?family=Big+Shoulders+Display:wght@700;900&family=IBM+Plex+Sans:wght@400;500;600&display=swap"
            )>,

            link_<(rel = "stylesheet", href = "style.css")>,

            title<>{"ILE -- I Love Emas"},

            script<(defer, src = "https://cdn.jsdelivr.net/npm/htmx.org@4.0.1/dist/htmx.min.js")>{},
            script<(defer, src = "https://cdn.jsdelivr.net/npm/htmx.org@4.0.1/dist/ext/hx-ws.min.js")>{}
        ),

        body<>(
            // Application markup
        )
    );
}
```

Use this general structure for the application entry point.

### 2.1 HTML Elements and Attributes

The `mup::html` engine uses C++-compatible names.

HTML elements and attributes containing hyphens are represented using underscores.

Examples:

| HTML | Mup |
|---|---|
| `class` | `class_` |
| `name` | `name_` |
| `hx-get` | `hx_get` |
| `hx-post` | `hx_post` |
| `hx-target` | `hx_target` |
| `hx-swap` | `hx_swap` |
| `hx-trigger` | `hx_trigger` |
| `hx-ws` | `hx_ws` |
| `data-id` | `data_id` |
| `aria-label` | `aria_label` |

The same convention applies to all HTMX attributes.

Do not write literal HTML strings when the template engine provides an appropriate element or attribute.

### 2.2 Compile-Time and Runtime Attributes

Mup supports compile-time and runtime attribute collections.

Compile-time attributes:

```cpp
form<(hx_trigger = "click", "hx-ws:send")>(
    // Children
);
```

Runtime attributes:

```cpp
bool hidden = true;

div_<>(
    (class_ = "card", hidden_ = hidden),
    "Card content"
);
```

Both approaches can be combined:

```cpp
return form<(hx_trigger = "click", "hx-ws:send")>(
    (
        class_ = "hand-slot " +
                 std::string(card.type == "spell" ? "blocked" : ""),
        hidden_ = hidden
    ),

    input<(type = "hidden", name_ = "action")>(
        (value = card.type == "spell" ? "place_spell" : "place_card")
    ),

    input<(type = "hidden", name_ = "card_id")>(
        (value = card.id)
    ),

    CardRender(),

    MaybeChild()
);
```

Use compile-time attributes when their values are static.

Use runtime attribute collections when their values depend on local variables or mock data.

Do not unnecessarily construct entire HTML fragments as strings.

### 2.3 Nested Elements and Conditional Components

Use ordinary C++ functions to compose HTML.

For example:

```cpp
std::string RenderCard() {
    using namespace mup::html;

    struct Card {
        bool hidden = true;
        std::string name = "Gold Investment";
        std::string type = "investment";
    };

    Card card;

    return div_<(class_ = "card")>(
        title<>(
            (class_ = card.type),
            card.type
        ),

        p<>(
            "This is a card named " + card.name
        )
    );
}
```

Local structs and local mock data are allowed when necessary.

Do not create global structs, global variables, global state, or shared application state.

### 2.4 Helper Functions

If a nested HTML expression becomes too long or difficult to read, extract smaller helper functions.

Public rendering functions must use PascalCase:

```cpp
std::string Dashboard();
std::string Sidebar();
std::string TransactionList();
std::string AttendanceCalendar();
```

Private-style helper functions should begin with a lowercase letter:

```cpp
std::string renderTransactionItem();
std::string renderStatusBadge();
std::string renderNavigationItem();
```

Use helper functions to keep rendering code readable and maintainable.

Helpers must also be defined in their own `.cpp` files.

---

## 3. Strict C++ Project Structure

All rendering functions must be implemented in separate `.cpp` files under `src/`.

Example:

```text
src/
├── main.cpp
├── Index.cpp
├── Dashboard.cpp
├── Sidebar.cpp
├── Header.cpp
├── BottomNavigation.cpp
├── TransactionList.cpp
├── TransactionDetail.cpp
├── TransactionForm.cpp
├── AttendanceDashboard.cpp
├── AttendanceCalendar.cpp
├── FaceAttendance.cpp
├── PerformanceDashboard.cpp
├── TransactionQueue.cpp
├── EmployeeList.cpp
├── EmployeeDetail.cpp
├── BranchDashboard.cpp
├── NotificationPanel.cpp
├── Modal.cpp
├── Toast.cpp
└── ...
```

You are free to create as many `.cpp` files as necessary.

### Mandatory rules

1. Each rendering function must have its own `.cpp` file.
2. Do not create header files.
3. Do not create `.hpp` or `.h` files for application components.
4. All rendering functions must be globally accessible.
5. Each main rendering function must return `std::string`.
6. Do not create global variables.
7. Do not create global structs or classes.
8. Do not create application state.
9. Do not introduce unnecessary abstractions or class hierarchies.
10. Use forward declarations where necessary.

For example:

```cpp
// src/Dashboard.cpp

#include <mup/html.h>

std::string Sidebar();
std::string Header();
std::string DashboardContent();

std::string Dashboard() {
    using namespace mup::html;

    return div_<(class_ = "app-layout")>(
        Sidebar(),

        div_<(class_ = "main-content")>(
            Header(),
            DashboardContent()
        )
    );
}
```

The `src/main.cpp` file is the entry point and should only select which rendering function to execute.

Example:

```cpp
#include <iostream>
#include <string>

std::string Index();

int main() {
    std::cout << Index() << std::endl;
}
```

During development, you may change `main.cpp` to test individual components or pages.

For example:

```cpp
std::string AttendanceCalendar();

int main() {
    std::cout << AttendanceCalendar() << std::endl;
}
```

Do not create a routing framework or application runtime. The main function is simply a convenient way to test generated HTML.

---

## 4. Build and Execution

Use the existing Carton build configuration.

Build and run the application using:

```bash
carton run
```

Do not introduce another build system.

You may modify the existing Carton configuration if necessary, but keep it compatible with the project's existing setup.

After implementing components:

1. Run `carton run`.
2. Fix all compilation errors.
3. Verify that the generated HTML is valid.
4. Check that all component functions are linked correctly.
5. Verify the output of the selected rendering function.

Do not stop after generating code. The project must compile and run.

---

## 5. HTMX 4 Requirements

HTMX 4 is the only interaction technology.

The application should use HTMX attributes directly in the generated HTML.

Examples of concepts to express through HTMX:

- Declarative interactions.
- Partial content replacement.
- Event-driven updates.
- Form interactions.
- Loading indicators.
- Modal content updates.
- Tab navigation.
- Search and filtering interactions.
- Pagination.
- Notifications.
- Out-of-band updates where appropriate.
- WebSocket event handling.
- Real-time UI update patterns.
- Cross-device synchronization patterns.

Use HTMX 4.0.1.

Do not silently fall back to HTMX 1.x or 2.x syntax. Consult HTMX 4 documentation when uncertain about an attribute, extension, or event.

### 5.1 No JavaScript Application Logic

Do not write JavaScript to implement application interactions.

Do not use:
- SolidJS signals.
- SolidJS stores.
- React hooks.
- JavaScript state variables.
- Custom JavaScript event handlers.
- JavaScript-based DOM manipulation.
- JavaScript-based application routing.
- JavaScript application frameworks.

Use HTML and HTMX declarative attributes.

The only JavaScript allowed is the HTMX library itself and its required extension.

### 5.2 No Backend or API

This is a frontend markup-generation task.

Do not implement any HTTP endpoints, controllers, API handlers, database operations, or WebSocket server.

Do not create backend C++ functions to handle HTMX requests.

HTMX attributes should express the intended interaction and update behavior, but they do not need to connect to a working backend.

Use clearly identifiable placeholder endpoint paths when an HTMX interaction requires a target, such as:

```html
hx-get="/demo/transactions"
hx-target="#transaction-list"
hx-swap="innerHTML"
```

These are illustrative frontend contracts only. Do not implement the endpoints.

Do not pretend that actual network requests, persistence, or synchronization work without a backend.

### 5.3 Mock Data and Mock State

If a component requires dynamic content, generate mock data locally inside its rendering function.

Example:

```cpp
std::string TransactionList() {
    using namespace mup::html;

    struct Transaction {
        std::string id;
        std::string customer;
        std::string status;
        double amount;
    };

    std::vector<Transaction> transactions = {
        {"TRX-001", "Ahmad", "pending", 2500000},
        {"TRX-002", "Budi", "completed", 5000000},
        {"TRX-003", "Citra", "processing", 3500000}
    };

    return div_<(id = "transaction-list")>(
        mup::each(transactions, [](Transaction &t) -> std::string {
            // Render transaction
        })
    );
}
```

Local mock data is allowed.

Local variables, temporary structs, and calculations are allowed.

However, do not introduce persistent state, global state, state containers, or state-management abstractions.

The generated HTML should be sufficient to demonstrate the intended interface.

### 5.4 Interactivity Without State

Represent interactive components using declarative HTMX markup.

For example, tabs should express their intended navigation and content-update behavior.

Buttons should have appropriate HTMX attributes.

Forms should have appropriate submission attributes.

Search fields should express their intended filtering behavior.

Modals should have appropriate content targets and dismissal controls.

However, do not implement a JavaScript state machine to make these components work.

If a backend response would normally be needed, provide a sensible placeholder target and mock the initial HTML content.

Do not introduce fake JavaScript functionality just to simulate interactions.

### 5.5 WebSocket and Inter-Device Synchronization

The application should demonstrate where real-time synchronization would fit into the UI.

Use HTMX WebSocket attributes and the `hx-ws` extension where appropriate.

Potential use cases:

- New transaction notifications.
- Transaction queue updates.
- Branch transaction status changes.
- Attendance check-in notifications.
- Employee attendance status.
- Dashboard activity updates.
- Real-time notification badges.
- Changes made by another employee or device.

Use meaningful WebSocket connection points and message targets in the markup.

Do not implement a WebSocket server, message broker, synchronization engine, or client-side synchronization state.

The purpose is to generate the complete HTMX markup expressing the intended synchronization behavior.

---

## 6. Application Design and Existing CSS

The primary styling foundation is:

```text
static/style.css
```

**Read and inspect `static/style.css` before generating the application.**

This is important.

Do not invent an entirely different visual design without first understanding the existing CSS.

The generated HTML must use the existing CSS classes and structure wherever applicable.

Requirements:

1. Preserve the existing visual identity.
2. Reuse existing CSS classes.
3. Follow the existing spacing, typography, colors, borders, shadows, and responsive layout.
4. Do not unnecessarily duplicate existing styles.
5. Avoid adding inline styles unless genuinely necessary.
6. Add new CSS only when an essential component has no suitable existing styling.
7. Do not remove existing styling just to simplify markup.
8. Ensure all pages look like parts of the same application.

The application should look professional, modern, and suitable for presenting to a real client.

Do not generate a generic admin dashboard unrelated to ILE.

---

## 7. Application Components and Pages

Generate the complete UI for the ILE application.

Do not limit implementation to the dashboard.

All pages, shared components, dialogs, tables, forms, empty states, loading states, notifications, and navigation elements needed to demonstrate the application must be generated.

Use reusable rendering functions.

### 7.1 Application Shell

Implement the complete application shell:

- Main application layout.
- Sidebar navigation.
- Header / top navigation.
- User profile section.
- Branch information.
- Notification panel.
- Main content container.
- Breadcrumbs where appropriate.
- Responsive mobile navigation.
- Bottom navigation if supported by the existing design.
- Modal container.
- Toast / notification container.

The application should provide a consistent shell across its pages.

### 7.2 Dashboard

Create a complete dashboard showing relevant business information.

Include:

- Overview statistics.
- Total transactions.
- Pending transactions.
- Completed transactions.
- Total employees.
- Attendance statistics.
- Branch activity.
- Recent transactions.
- Recent activities.
- Performance summaries.
- Attendance map.
- Notifications and alerts.

Use realistic Indonesian names, currency formatting (Rupiah), dates, and business scenarios.

Avoid generic placeholder text such as Lorem Ipsum.

### 7.3 Transaction Management

Implement the complete transaction management experience.

Include:

- Transaction list.
- Transaction table.
- Transaction status indicators.
- Transaction details.
- Transaction creation form.
- Transaction editing form.
- Transaction history.
- Transaction search.
- Filters.
- Date filtering.
- Status filtering.
- Pagination.
- Empty states.
- Loading states.
- Confirmation dialogs.
- Transaction queue.

Transactions should use realistic examples related to ILE's gold business.

Include appropriate information such as:

- Transaction ID.
- Customer name.
- Transaction type.
- Gold weight.
- Gold price.
- Total amount.
- Branch.
- Employee.
- Transaction date.
- Transaction status.

**Important permission requirement:**

Branch staff must also be able to create a new transaction.

Creating a new transaction must NOT be exclusive to branch leaders.

Both branch leaders and branch staff should have access to the `Transaksi Baru` action, subject to their appropriate roles.

### 7.4 Attendance Management

Implement the complete attendance experience.

Include:

- Attendance dashboard.
- Attendance statistics.
- Employee attendance list.
- Check-in information.
- Check-out information.
- Attendance status.
- Late attendance indicators.
- Attendance history.
- Attendance calendar.
- Attendance detail view.
- Location information.
- Attendance map.
- Face attendance interface.

#### Face Attendance (`Absensi Wajah`)

Create a convincing simulated face-attendance interface.

Include:

- Camera preview placeholder or attractive simulated camera frame.
- Face positioning guide.
- Face detection status.
- Face verification status.
- Employee identity information.
- Check-in / check-out action.
- Success state.
- Failure state.
- Loading / processing state.
- Instructions for positioning the face.

This is a visual demonstration only.

Do not implement actual facial recognition or camera-processing infrastructure.

Use mock data and simulated visual states.

#### Attendance Calendar (`Kalender Absensi`)

Create a complete attendance calendar.

Include:

- Monthly calendar.
- Previous / next month controls.
- Daily attendance indicators.
- Present.
- Absent.
- Late.
- Leave.
- Holiday.
- Selected-day details.
- Employee attendance summaries.

The calendar must look complete and visually informative.

#### Attendance Location

Attendance records should visually demonstrate that check-in and check-out capture employee location.

The dashboard should include a map showing mock attendance locations.

Use appropriate map markers, employee information, and attendance details.

Do not implement actual geolocation collection.

### 7.5 Employee Performance (`Kinerja`)

Create a performance dashboard.

Include:

- Overall performance metrics.
- Individual employee performance.
- Transaction volume.
- Transaction value.
- Attendance rate.
- Productivity.
- Performance ranking.
- Performance trends.
- Date range filtering.
- Employee detail view.

Use realistic mock data and visual charts where appropriate.

### 7.6 Transaction Queue (`Antrian Transaksi`)

Create a transaction queue interface.

Include:

- Current queue.
- Queue number.
- Customer name.
- Transaction type.
- Assigned employee.
- Waiting duration.
- Queue status.
- Processing status.
- Completed status.
- Queue statistics.
- Queue activity.

Demonstrate how queue changes could be reflected through HTMX WebSocket updates.

### 7.7 Employee Management

Include:

- Employee list.
- Employee details.
- Employee profile.
- Employee role.
- Branch assignment.
- Employment status.
- Attendance summary.
- Performance summary.
- Employee search.
- Employee filtering.

Use realistic Indonesian employee names.

### 7.8 Branch Management

Include the relevant branch-management experience.

Show:

- Branch information.
- Branch employees.
- Branch activity.
- Branch transaction summaries.
- Branch attendance.
- Branch performance.

Ensure that branch-level functionality is represented consistently throughout the application.

### 7.9 Notifications

Implement a reusable notification interface.

Include:

- Notification dropdown or panel.
- Notification badges.
- Transaction notifications.
- Attendance notifications.
- Queue notifications.
- Employee activity notifications.
- Read / unread visual states.
- Notification timestamps.

Demonstrate the intended real-time notification update behavior through HTMX markup.

### 7.10 Modals and Shared Components

Create reusable components for:

- Modal.
- Confirmation dialog.
- Toast.
- Status badge.
- Statistic card.
- Search input.
- Filter dropdown.
- Pagination.
- Data table.
- Empty state.
- Loading indicator.
- Form field.
- Date selector.
- Employee card.
- Transaction card.
- Notification item.

Do not duplicate the same HTML structure across different pages.

Extract reusable rendering functions whenever appropriate.

---

## 8. Navigation and Tab Behavior

Navigation must be consistent throughout the application.

Pay particular attention to the previous tab-related problems:

1. The selected tab must visually highlight the correct item.
2. Clicking another tab must not leave the first tab highlighted.
3. The tab list must never unexpectedly change or mutate after clicking another tab.
4. The displayed content must correspond to the selected tab.
5. All navigation items must have stable identities and consistent ordering.
6. Active navigation styling must be represented correctly in the generated markup.
7. Navigation should work consistently across desktop and mobile layouts.

Do not hardcode every tab as active.

Generate the correct initial active state for the selected page.

Where an HTMX response would normally update the active navigation state, express the intended update through HTMX markup rather than JavaScript state.

---

## 9. Responsive Design

The application must be responsive.

Support:

- Desktop.
- Laptop.
- Tablet.
- Mobile.

Pay special attention to:

- Sidebar behavior.
- Navigation.
- Tables.
- Transaction forms.
- Modals.
- Calendar.
- Dashboard cards.
- Charts.
- Employee lists.

On smaller screens, components should adapt naturally rather than simply shrinking desktop layouts.

Use the responsive styling already provided by `static/style.css`.

---

## 10. Completeness and Quality Requirements

This is a complete client-presentation demonstration.

Do not deliver:

- A dashboard with empty pages.
- Navigation links that lead nowhere visually.
- Components containing TODO placeholders.
- Generic placeholder content.
- Incomplete transaction forms.
- A calendar without attendance data.
- A face-attendance page that only contains a button.
- A performance page without meaningful metrics.
- A queue page without queue items.
- Empty modals.
- Missing mobile navigation.
- Only a subset of the requested components.

Every page should have realistic mock content.

Every important component should have a corresponding rendering function.

Every page should be visually complete, even though no backend exists.

Use local mock data to demonstrate different statuses and scenarios.

Do not spend time implementing backend functionality that is explicitly outside this task.

---

## 11. Implementation Workflow

Follow this sequence:

### Phase 1: Inspect

1. Inspect the existing project structure.
2. Read `static/style.css` thoroughly.
3. Understand the existing visual system.
4. Inspect the existing Carton configuration.
5. Identify available Mup HTML template APIs and conventions.
6. Identify existing assets that can be reused.

Do not assume the template engine supports APIs that have not been verified.

### Phase 2: Plan Components

Identify all pages and shared components.

Organize them into separate `.cpp` files.

Use small, reusable rendering functions.

Avoid creating header files.

### Phase 3: Build the Application Shell

Implement:

- `Index()`.
- `Sidebar()`.
- `Header()`.
- Main navigation.
- Main content layout.
- Notification container.
- Modal container.

Ensure the generated HTML structure follows the existing CSS.

### Phase 4: Build Application Pages

Implement all the requested pages:

- Dashboard.
- Transaction management.
- Attendance dashboard.
- Face attendance.
- Attendance calendar.
- Performance.
- Transaction queue.
- Employee management.
- Branch management.
- Notifications.

### Phase 5: Build Reusable Components

Extract repeated structures into separate functions.

Ensure consistent styling and markup across pages.

### Phase 6: Add HTMX Markup

Add declarative HTMX attributes for:

- Navigation.
- Tabs.
- Forms.
- Search.
- Filters.
- Pagination.
- Modals.
- Partial updates.
- Notifications.
- WebSocket synchronization patterns.

Do not introduce JavaScript state or backend code.

### Phase 7: Compile and Verify

Run:

```bash
carton run
```

Fix all compilation errors.

Test different rendering functions by changing `src/main.cpp`.

Verify the generated HTML for each important page.

Check the consistency of the generated markup with `static/style.css`.

---

## 12. Final Constraints (Must Follow)

| Requirement | Rule |
|---|---|
| Language | C++ |
| HTML engine | `mup::html` |
| Interaction | HTMX 4.0.1 |
| WebSocket extension | HTMX `hx-ws` |
| Styling | Existing `static/style.css` |
| Rendering | Global `std::string FunctionName()` functions |
| Function organization | One function per `.cpp` file |
| Source directory | `src/` |
| Headers | Do not create any |
| Global variables | Not allowed |
| Global structs/classes | Not allowed |
| Local mock data | Allowed |
| Local structs | Allowed |
| Application state | Not allowed |
| SolidJS / React / Vue | Not allowed |
| Custom JavaScript | Not allowed |
| Backend | Not allowed |
| API implementation | Not allowed |
| Database | Not allowed |
| WebSocket server | Not allowed |
| Helper functions | Allowed; names begin with lowercase |
| Additional `.cpp` files | Freely allowed |
| Entry point | `src/main.cpp` |
| Build and run | `carton run` |

## 13. Definition of Done

The task is complete when:

- The complete ILE application UI has been generated.
- All requested pages and components have been implemented.
- Every rendering function is organized into its own `.cpp` file.
- All HTML is generated using `mup::html`.
- HTMX 4 attributes express the intended interactions.
- WebSocket synchronization patterns are represented where appropriate.
- No SolidJS or other frontend framework remains.
- No custom JavaScript application logic exists.
- No backend, API, database, or persistent application state has been introduced.
- All components use the existing styling conventions.
- The application is responsive.
- Navigation and active-tab behavior are correctly represented.
- Branch staff can create new transactions.
- Face attendance, attendance calendar, performance, and transaction queue are fully demonstrated.
- The application compiles and runs successfully with `carton run`.

**Most importantly: prioritize completeness and visual quality.**

The objective is to present a convincing, fully designed ILE application to a client. Generate all the necessary HTML components and HTMX markup for the entire application, not merely a few sample components or a dashboard.
