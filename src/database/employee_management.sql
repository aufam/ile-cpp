PRAGMA foreign_keys = ON;

BEGIN IMMEDIATE;

ALTER TABLE employees
    ADD COLUMN is_active INTEGER NOT NULL DEFAULT 1 CHECK (is_active IN (0, 1));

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

CREATE INDEX idx_employee_changes_created
    ON employee_changes(created_at DESC, id DESC);

COMMIT;
