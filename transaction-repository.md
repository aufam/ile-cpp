# Customer Intake and Transaction History

The Add Customer form uses `transactions?mode=create`. The transaction history
uses `transactions`, and transaction details remain at `transactions?id=<id>`.

## Add Customer

`GET /transactions?mode=create` is available to Branch Staff and Branch
Leaders. The form posts URL-encoded fields to `POST /transactions`:

| Field | Meaning |
|---|---|
| `action` | `create` |
| `customer_name` | Full or short customer name |
| `customer_identifier` | Optional national ID, passport number, or phone |
| `customer_source` | `instagram` or `radio` |
| `type` | `0` buy jewelry from customer; `1` sell jewelry to customer |

The handler uses the authenticated employee and calls
`create_transaction_draft(employee, customer_identifier, customer_name,
customer_source, type)`. The Repository validates the input, assigns the
employee's branch, and creates a zero-item draft. Return `ile::html::Toast(...)`
after the draft is created.

## Transaction History

The initial `GET /transactions` shows today's transactions. Staff see only
transactions they created; Branch Leaders see transactions from their branch;
Management and HR see all branches.

The filter form posts `action=filter` to `POST /transactions`. Supported fields:

- `date_from` / `date_to`: inclusive date range. If both are blank, results
  remain scoped to today.
- `appraiser`: employee name or employee ID.
- `customer_name`: full or short customer name.
- `branch_id`: available to Management and HR.
- `item_name`: catalog item name or variant.
- `type`: `-1` for all, `0` for buy from customer, or `1` for sell to customer.

The handler creates a `TransactionFilters`, calls
`repo.get_transactions(employee, filters)`, then returns
`ile::html::TransactionHistoryPartial(employee, transactions)`. The response
uses the `transaction-table` `hx-partial` ID to refresh only the table while
leaving the filters in place.

History status is derived for display rather than relying solely on the stored
enum:

- **Draft** when the transaction has no items.
- **In progress** when it has at least one item and is dated today.
- **Expired** when it has items but its transaction date is earlier than today.
  This display state does not change the stored status.
- **Completed** when payment is complete.

Legacy cancelled records remain labeled **Cancelled**.

## Transaction detail and appraisal

`GET /transactions?id=<id>` shows the transaction detail. Branch Staff and
Branch Leaders can edit customer details and appraisal measurements only when
the transaction is dated today and has no recorded payment. The same branch,
date, and payment guards are enforced by Repository writes. Management and HR,
completed transactions, and older transactions are read-only.

URL-encoded detail actions post back to `/transactions?id=<id>` and refresh the
`transaction-detail-content` partial. The workflow records appraisal items,
photos, review, and confirmation. A transaction can be completed only by
recording the full outstanding balance; there is no partial-payment control.
Photos post as multipart data to `/transactions/photo?id=<id>`.

The Presentation picker is available to Branch Staff and Branch Leaders.
Management and HR receive `presentation?id=<id>` links only for completed or
confirmed transactions.

## Schema and migration

`customer_id` remains as the legacy numeric field. `customer_identifier` stores
the optional text ID, and `customer_source` stores the referral source.
Fresh databases get the new columns from `src/database/schema.sql`. Existing
databases must run `src/database/transactions_customer_fields.sql` once before
using the updated Repository queries.
