# Transaction and Presentation Repository Guide

This note describes the Repository data needed by the Transactions and
Presentation pages. The pages use root-level URLs; transaction details use a
query parameter, for example `transactions?id=42`.

## Page data

| Page | Repository call | Purpose |
|---|---|---|
| Transactions list | `get_transactions(employee)` | Lists today's transactions in the employee's branch. Management sees today's transactions across branches. |
| New/edit measurement form | `get_catalog_items()` | Supplies the available item names, variants, and catalog purity. |
| Transaction detail/resume | `get_transaction(employee, transaction_id)` | Loads customer details, status, saved progress, measurements, and photo paths. |
| Presentation picker | `get_presentable_transactions(employee)` | Lists submitted or completed transactions, including earlier dates. |
| Customer presentation | `get_transaction(employee, transaction_id)` | Supplies the transaction and measurement results for the customer-facing page. |

Repository access is scoped from the supplied `Employee`: Branch Staff and
Branch Leaders can read and update transactions for their branch; Management
can read across branches; HR is not granted transaction access. Transaction
operations do not rely on the HTTP `sessions` table.

## Progressive workflow

1. **Create a draft** with `create_transaction_draft(employee, customer_id,
   customer_name, type)`. The Repository assigns the employee's branch and
   returns the new transaction ID.
2. **Capture appraisal data** with `add_transaction_item(...)`. Additional
   jewelry items can be added to the same draft. Correct or remove a line with
   `update_transaction_item(...)` or `remove_transaction_item(...)`.
3. **Attach/replace measurement photos** with
   `update_transaction_photo(employee, transaction_id, item_id, kind, path)`.
   `kind` identifies the jewelry, scale, or XRF photo; the path is relative,
   such as `images/appraisal/<filename>`.
4. **Review and submit** with `advance_transaction_to_review(...)`,
   `return_transaction_to_measurements(...)`, and `submit_transaction(...)`.
   Progress is stored on the existing `transactions.current_step` column, so
   reopening the transaction resumes its saved step.
5. **Record payment or cancel** with `record_transaction_payment(...)` or
   `cancel_transaction(...)`. Partial payments remain pending; the transaction
   becomes completed when its total has been paid.

### Measurement values

- `weight_mg` is stored in milligrams; the form accepts grams.
- `purity` is stored as a fraction from `0` to `1`; the form accepts percent.
- `condition` uses the `ItemCondition` enum.
- `subtotal` is the appraisal value for the line, in IDR.
- Appraisal notes and jewelry/scale/XRF photo paths are stored on the existing
  `transaction_items` row.

The Repository does not calculate business pricing rules; the supplied
appraisal subtotal is persisted as entered.

## POST form responses

Transaction forms post to the root `transactions` page with the transaction ID
in the query string when applicable. A hidden `action` field identifies the
operation (for example `add-item`, `update-item`, `upload-photo`, `submit`, or
`payment`). The upload form uses `multipart/form-data`.

The HTTP handler should call the corresponding Repository method and return
`ile::html::Toast(message)` as the HTMX partial response. `main.cpp` is not
modified here; wiring these POST handlers remains an HTTP-service task.

## Schema

The workflow uses only tables declared in `src/database/schema.sql`. The schema
adds progress/update fields to `transactions` and purity, notes, and photo-path
fields to `transaction_items`; no separate workflow or image tables are used.
