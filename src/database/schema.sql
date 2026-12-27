PRAGMA foreign_keys = ON;

-- Journal mode: persistent across connections and database reopenings.
PRAGMA journal_mode = WAL;

/*
 * Employees & Branches
 */

CREATE TABLE branches (
    id          INTEGER PRIMARY KEY,
    name        TEXT NOT NULL,
    leader_id   INTEGER REFERENCES employees(id),
    latitude    REAL NOT NULL,
    longitude   REAL NOT NULL,
    map         TEXT NOT NULL
);

CREATE TABLE employees (
    id              INTEGER PRIMARY KEY,
    nik             TEXT NOT NULL UNIQUE,
    name            TEXT NOT NULL,
    password        TEXT NOT NULL,
    face_embedding  BLOB NOT NULL,
    role            INTEGER NOT NULL,
    branch_id       INTEGER REFERENCES branches(id), -- null means management
    salary          INTEGER NOT NULL,
    is_active       INTEGER NOT NULL DEFAULT 1 CHECK (is_active IN (0, 1))
);

CREATE TABLE employee_changes (
    id            INTEGER PRIMARY KEY,
    actor_id      INTEGER REFERENCES employees(id) ON DELETE SET NULL,
    actor_name    TEXT NOT NULL,
    employee_id   INTEGER REFERENCES employees(id) ON DELETE SET NULL,
    employee_nik  TEXT NOT NULL,
    employee_name TEXT NOT NULL,
    action        TEXT NOT NULL CHECK (action IN ('Added', 'Role changed', 'Removed', 'Reactivated')),
    details       TEXT NOT NULL DEFAULT '',
    created_at    TEXT NOT NULL DEFAULT (datetime('now', 'localtime'))
);

/*
 * Sessions
 */

CREATE TABLE sessions (
    id          INTEGER PRIMARY KEY,
    session_id  TEXT NOT NULL UNIQUE,
    employee_id INTEGER NOT NULL REFERENCES employees(id) ON DELETE CASCADE,
    last_page   INTEGER NOT NULL DEFAULT 0 CHECK (last_page BETWEEN 0 AND 10)
);

/*
 * Items
 */

CREATE TABLE items (
    id          INTEGER PRIMARY KEY,
    type        INTEGER NOT NULL CHECK (type BETWEEN 0 AND 7),
    category    INTEGER NOT NULL CHECK (category BETWEEN 0 AND 5),
    name        TEXT NOT NULL,
    variant     TEXT NOT NULL DEFAULT '',
    purity      REAL NOT NULL DEFAULT 0,
    unit        INTEGER NOT NULL CHECK (unit BETWEEN 0 AND 1),
    description TEXT NOT NULL DEFAULT ''
);

/*
 * Price Lists
 */

CREATE TABLE price_lists (
    id             INTEGER PRIMARY KEY,
    branch_id      INTEGER NOT NULL REFERENCES branches(id),
    effective_date TEXT NOT NULL,
    created_at     TEXT NOT NULL,
    created_by     INTEGER NOT NULL REFERENCES employees(id)
);

/*
 * Prices
 */

CREATE TABLE prices (
    id            INTEGER PRIMARY KEY,
    price_list_id INTEGER NOT NULL REFERENCES price_lists(id) ON DELETE CASCADE,
    item_id       INTEGER NOT NULL REFERENCES items(id),
    price         INTEGER NOT NULL CHECK (price > 0),
    UNIQUE (price_list_id, item_id)
);

/*
 * Transactions
 */

CREATE TABLE transactions (
    id                 INTEGER PRIMARY KEY,
    branch_id          INTEGER NOT NULL REFERENCES branches(id),
    employee_id        INTEGER NOT NULL REFERENCES employees(id),
    customer_id        INTEGER NOT NULL DEFAULT 0,
    customer_identifier TEXT NOT NULL DEFAULT '',
    customer_source    TEXT NOT NULL DEFAULT '' CHECK (customer_source IN ('', 'instagram', 'radio')),
    customer_name      TEXT NOT NULL,
    type               INTEGER NOT NULL CHECK (type BETWEEN 0 AND 1),
    status             INTEGER NOT NULL DEFAULT 0 CHECK (status BETWEEN 0 AND 3),
    current_step       INTEGER NOT NULL DEFAULT 1 CHECK (current_step BETWEEN 1 AND 4),
    transaction_number TEXT NOT NULL,
    transaction_date   TEXT NOT NULL,
    updated_at         TEXT NOT NULL DEFAULT (datetime('now', 'localtime')),
    updated_by         INTEGER REFERENCES employees(id),
    notes              TEXT NOT NULL DEFAULT '',
    subtotal           INTEGER NOT NULL DEFAULT 0,
    discount           INTEGER NOT NULL DEFAULT 0,
    total              INTEGER NOT NULL DEFAULT 0,
    paid_amount        INTEGER NOT NULL DEFAULT 0,
    payment_status     INTEGER NOT NULL DEFAULT 0 CHECK (payment_status BETWEEN 0 AND 2)
);

CREATE TABLE transaction_items (
    id          INTEGER PRIMARY KEY,
    transaction_id INTEGER NOT NULL REFERENCES transactions(id) ON DELETE CASCADE,
    item_id     INTEGER NOT NULL REFERENCES items(id),
    price_id    INTEGER REFERENCES prices(id),
    name        TEXT NOT NULL,
    variant     TEXT NOT NULL DEFAULT '',
    weight_mg   INTEGER NOT NULL,
    purity      REAL NOT NULL DEFAULT 0 CHECK (purity BETWEEN 0 AND 1),
    condition   INTEGER NOT NULL CHECK (condition BETWEEN 0 AND 4),
    adjustment  INTEGER NOT NULL DEFAULT 0,
    subtotal    INTEGER NOT NULL,
    appraisal_notes TEXT NOT NULL DEFAULT '',
    jewelry_photo   TEXT NOT NULL DEFAULT '',
    scale_photo     TEXT NOT NULL DEFAULT '',
    xrf_photo       TEXT NOT NULL DEFAULT ''
);

/*
 * Payments
 */

CREATE TABLE payments (
    id             INTEGER PRIMARY KEY,
    transaction_id INTEGER NOT NULL REFERENCES transactions(id) ON DELETE CASCADE,
    method         INTEGER NOT NULL CHECK (method BETWEEN 0 AND 2),
    amount         INTEGER NOT NULL CHECK (amount > 0)
);

/*
 * Attendance
 */

CREATE TABLE attendances (
    id          INTEGER PRIMARY KEY,
    type        INTEGER NOT NULL CHECK (type BETWEEN 0 AND 1),
    employee_id INTEGER NOT NULL REFERENCES employees(id),
    date        TEXT NOT NULL,
    time        TEXT NOT NULL,
    latitude    REAL NOT NULL,
    longitude   REAL NOT NULL
);

/*
 * Indexes
 */

CREATE INDEX idx_employees_branch
    ON employees(branch_id);

CREATE INDEX idx_employee_changes_created
    ON employee_changes(created_at DESC, id DESC);

CREATE INDEX idx_sessions_employee
    ON sessions(employee_id);

CREATE INDEX idx_prices_item
    ON prices(item_id);

CREATE INDEX idx_price_lists_branch_date
    ON price_lists(branch_id, effective_date);

CREATE INDEX idx_transactions_branch_date
    ON transactions(branch_id, transaction_date);

CREATE INDEX idx_transactions_employee
    ON transactions(employee_id);

CREATE INDEX idx_transactions_branch_status_date
    ON transactions(branch_id, status, transaction_date);

CREATE INDEX idx_transaction_items_transaction
    ON transaction_items(transaction_id);

CREATE INDEX idx_payments_transaction
    ON payments(transaction_id);

CREATE INDEX idx_attendances_employee_date
    ON attendances(employee_id, date);
