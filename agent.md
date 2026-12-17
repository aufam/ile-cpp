# Dashboard UI Implementation

I've been rewriting this codebase, and your previously generated code has been moved to a backup.

For now, your task is to **complete `src/html/app.cpp` and `src/html/dashboard.cpp`**. The primary goal is to create a good-looking, functional dashboard that fits the existing codebase and conventions.

## Project Structure

The project is organized as follows:

- `src/domain/`: C++ struct definitions.
- `src/database/`: SQLite database schema.
- `src/html/`: HTML generation.
- `src/repository/`: Bridges C++ application logic and SQLite.

The project uses the following libraries:

- `brb`: HTTP framework.
- `cpx`: SQL library.
- `mup`: HTML generator.

The codebase is relatively straightforward. Inspect the existing implementation and follow its established patterns rather than introducing unnecessary abstractions or new conventions.

## HTML Conventions

Within `src/html/`:

- Page functions and HTMX partial functions use PascalCase and are exported.
- Components use snake_case and are not exported.
- Components should be implemented as reusable internal building blocks where appropriate.

Refer to `src/html/toast.cpp` for an example of the existing HTML generation style and conventions.

## HTMX

This project uses HTMX 4.0.2, which supports `hx-partial`.

**Use `hx-partial` exclusively for HTMX partial updates.**

Do not use:
- `hx-swap`
- `hx-swap-oob`
- `hx-target`

Follow the existing HTMX integration and HTML generation patterns in the codebase.

## Dashboard Requirements

The goal is to create a dashboard that looks good, is easy to understand, and presents useful information at a glance.

Some dashboard elements will contain data that needs to be updated dynamically by the server. For example, the total transaction count.

For these elements:

1. Render an empty placeholder in `Dashboard()`.
2. Implement a corresponding exported partial function that renders the actual content inside an `hx-partial`.
3. Keep the partial's ID consistent with its placeholder.

For example:

```cpp
// In Dashboard()
<>
    ...
    <div total-transaction></div>
</>
```

```cpp
// In TotalTransaction()
<hx-partial id="total-transaction">
    (content)
</hx-partial>
```

Apply this pattern to other dashboard elements that require dynamic server updates.

We will eventually use Server-Sent Events (SSE) to broadcast real-time updates to all employees. However, **SSE integration is out of scope for this task**. For now, focus on the dashboard layout, HTML, components, and partial functions.

## Constraints

- Do not modify `src/main.cpp` yet.
- Do not modify, add, or delete the following database tables:
  - `employees`
  - `branches`
  - `items`
- You may add new struct definitions to `src/domain/lib.cppm`, but do not modify existing struct definitions.
- You may modify `static/styles.css` to improve the dashboard's appearance.
- You may modify `test/main.cpp` as a playground for developing and testing the generated HTML.

## Testing

Use the following command to run the HTML playground:

```sh
carton run --bin=test
```

Use it to verify that the generated HTML works as expected and that the dashboard renders correctly.

## Before You Begin

Inspect the existing codebase, its HTML generation patterns, available domain structs, and repository interfaces.

Before implementing the dashboard, **explain what information, metrics, and sections you intend to display**, along with your proposed dashboard layout.

Ask me if anything is unclear or if you need additional information about the application's requirements.

Once the proposed dashboard content and layout are clear, proceed with the implementation.


