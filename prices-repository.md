# Prices Page Wiring Guide

This note describes how to connect the Prices page to HTTP routes. The page uses
root-level relative URLs: Management can choose a branch with
`prices?branch_id=3`; publishing posts to `prices`.

## GET `/prices`

1. Read the authenticated `Employee` from the session middleware.
2. Load branches with `repo.get_price_branches(employee)`.
3. Choose the price-list branch:
   - Management: use the validated `branch_id` query parameter, or default to
     an available branch.
   - Branch Leaders and Branch Staff: always use `employee.branch_id`; do not
     trust a query parameter to select another branch.
   - HR may read any branch through the Repository, but the current page only
     renders a branch selector for Management.
4. Load the data with
   `repo.get_branch_price_list(employee, branch_id)`, then render with
   `ile::html::Prices(employee, branch, branches, price_list)`.

The renderer returns the full application page, including the shared shell.
`get_branch_price_list` enforces branch visibility for branch employees; the
handler should still select the branch according to the rules above.

## POST `/prices`

The edit form posts URL-encoded fields:

| Field | Meaning |
|---|---|
| `action` | `publish` |
| `branch_id` | Branch whose prices are being published |
| `price_<item_id>` | Positive integer IDR price for a catalog item |

The handler should:

1. Require the URL-encoded form body and read the authenticated employee.
2. Check that `action` is `publish`.
3. Load the selected branch's current list and build updates only for known
   catalog item IDs. Parse each price as a positive integer; reject missing,
   malformed, duplicate, or unknown item values as appropriate.
4. Call
   `repo.publish_branch_prices(employee, branch_id, updates)`.
5. Return `ile::html::Toast("Harga berhasil diterbitkan")` for the HTMX
   response. `Toast()` renders the `toast-host` `hx-partial`; the existing
   recovery middleware also converts `std::invalid_argument` errors to a toast.

`publish_branch_prices` permits Management and HR to update any branch, and a
Branch Leader to update only their assigned branch. It validates positive
prices and duplicate item IDs, then creates a new price-list revision, copies
the previous prices, applies the submitted updates, and commits them together.

## Route outline

Register the routes alongside the other authenticated pages in `src/main.cpp`:

```cpp
engine.GET("/prices", session, /* load data and render ile::html::Prices */);
engine.POST("/prices", form_urlencoded, string_body, session,
            /* parse fields, publish updates, return ile::html::Toast */);
```

The GET form sends `branch_id` as a query parameter. The POST form uses
`hx-post="prices"` and also has a normal `action="prices"` fallback. Keep the
existing relative-URL convention and return the toast partial on successful
POSTs rather than a full page.

## Schema and seed data

`prices.price_list_id` links prices to the existing branch-specific
`price_lists` table. Fresh databases should apply `src/database/schema.sql`,
then the employee and item seed files, followed by
`src/database/prices_seed.sql`. That seed supplies illustrative IDR prices for
each branch and catalog item. An older `database.db` needs to be rebuilt or
migrated before these Repository queries can run against it.

HTTP routes are not wired yet; this guide documents the remaining integration
work. The page, Repository methods, and `prices-smoke` test command are already
in place.
