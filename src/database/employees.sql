PRAGMA foreign_keys = ON;

BEGIN TRANSACTION;

-- 1. Insert branch without leader.
INSERT INTO branches (name, latitude, longitude, map)
VALUES ('Jakarta Barat', -6.1503127, 106.7117008, 'images/map-jakarta-barat.png');

-- 2. Insert employees.
-- Assuming role: BranchStaff=0, BranchLeader=1, Management=2, HR=3.

INSERT INTO employees (nik, name, password, face_embedding, role, branch_id, salary)
VALUES ('001', 'Lisa', 'iloveemas', X'EF12', 0, last_insert_rowid(), 10000000);

INSERT INTO employees (nik, name, password, face_embedding, role, branch_id, salary)
VALUES ('002', 'Nanda', 'iloveemas', X'ABCD', 1, (SELECT id FROM branches WHERE name = 'Jakarta Barat'), 20000000);

INSERT INTO employees (nik, name, password, face_embedding, role, branch_id, salary)
VALUES ('003', 'Bita', 'iloveemas', X'3456', 2, NULL, 30000000);

INSERT INTO employees (nik, name, password, face_embedding, role, branch_id, salary)
VALUES ('004', 'Cahya', 'iloveemas', X'3456', 3, NULL, 15000000);

-- 3. Assign Bita as branch leader.
UPDATE branches
SET leader_id = (SELECT id FROM employees WHERE nik = '002')
WHERE id = (SELECT id FROM branches WHERE name = 'Jakarta Barat');

COMMIT;
