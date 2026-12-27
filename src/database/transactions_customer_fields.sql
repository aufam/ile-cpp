PRAGMA foreign_keys = ON;

BEGIN IMMEDIATE;

ALTER TABLE transactions
    ADD COLUMN customer_identifier TEXT NOT NULL DEFAULT '';

ALTER TABLE transactions
    ADD COLUMN customer_source TEXT NOT NULL DEFAULT '' CHECK (customer_source IN ('', 'instagram', 'radio'));

UPDATE transactions
SET customer_identifier = CAST(customer_id AS TEXT)
WHERE customer_id != 0 AND customer_identifier = '';

COMMIT;
