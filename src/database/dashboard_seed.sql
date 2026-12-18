PRAGMA foreign_keys = ON;

BEGIN IMMEDIATE;

-- Seed one rolling week (today and the previous six days). Dates are evaluated
-- when this file runs, so rerunning it on a later day advances the sample data.
WITH RECURSIVE days(days_ago) AS (
    SELECT 6
    UNION ALL
    SELECT days_ago - 1 FROM days WHERE days_ago > 0
),
templates(nik, sequence, type, status, time, amount, customer_name) AS (
    VALUES
        ('001', 1, 0, 2, '08:14:00', 1250000, 'Dewi Anggraini'),
        ('001', 2, 1, 2, '09:20:00', 2050000, 'Rizky Pratama'),
        ('001', 3, 0, 1, '10:35:00',  850000, 'Maya Putri'),
        ('002', 4, 0, 2, '08:48:00', 5200000, 'Siti Rahma'),
        ('002', 5, 1, 2, '10:12:00', 3800000, 'Andi Wijaya'),
        ('002', 6, 0, 1, '11:06:00', 2400000, 'Nina Safitri'),
        ('002', 7, 1, 2, '13:42:00', 4600000, 'Fajar Nugraha')
),
candidates AS (
    SELECT
        employee.branch_id,
        employee.id AS employee_id,
        5000 + days.days_ago * 10 + templates.sequence AS customer_id,
        templates.customer_name,
        templates.type,
        templates.status,
        'MOCK-' ||
            strftime('%Y%m%d', date('now', 'localtime', printf('-%d days', days.days_ago))) ||
            '-' || printf('%02d', templates.sequence) AS transaction_number,
        date('now', 'localtime', printf('-%d days', days.days_ago)) || ' ' || templates.time AS transaction_date,
        templates.amount + (6 - days.days_ago) * templates.sequence * 10000 AS total,
        templates.status AS transaction_status
    FROM days
    CROSS JOIN templates
    JOIN employees AS employee ON employee.nik = templates.nik
    WHERE employee.branch_id IS NOT NULL
)
INSERT INTO transactions (
    branch_id, employee_id, customer_id, customer_name, type, status,
    current_step, transaction_number, transaction_date, updated_at, updated_by, notes,
    subtotal, discount, total, paid_amount, payment_status
)
SELECT
    branch_id, employee_id, customer_id, customer_name, type, transaction_status,
    CASE WHEN transaction_status = 0 THEN 2 ELSE 4 END,
    transaction_number, transaction_date, datetime('now', 'localtime'), employee_id, '',
    total, 0, total,
    CASE WHEN transaction_status = 2 THEN total ELSE 0 END,
    CASE WHEN transaction_status = 2 THEN 2 ELSE 0 END
FROM candidates
WHERE NOT EXISTS (
    SELECT 1
    FROM transactions AS existing
    WHERE existing.transaction_number = candidates.transaction_number
);

-- Add one representative gold item to each seeded transaction.
INSERT INTO transaction_items (
    transaction_id, item_id, price_id, name, variant, weight_mg, purity, condition,
    adjustment, subtotal, appraisal_notes
)
SELECT
    tx.id,
    (SELECT item.id FROM items AS item WHERE item.type = 0 ORDER BY item.id LIMIT 1),
    NULL,
    'Gold',
    'Perhiasan / batangan',
    10000,
    0.916,
    1,
    0,
    tx.total,
    'Contoh hasil pemeriksaan untuk mengisi riwayat operasional.'
FROM transactions AS tx
WHERE tx.transaction_number LIKE 'MOCK-%'
  AND NOT EXISTS (
      SELECT 1
      FROM transaction_items AS existing
      WHERE existing.transaction_id = tx.id
  );

-- Completed transactions are paid in cash; pending transactions remain unpaid.
INSERT INTO payments (transaction_id, method, amount)
SELECT tx.id, 0, tx.paid_amount
FROM transactions AS tx
WHERE tx.transaction_number LIKE 'MOCK-%'
  AND tx.paid_amount > 0
  AND NOT EXISTS (
      SELECT 1
      FROM payments AS existing
      WHERE existing.transaction_id = tx.id
  );

-- Seed check-ins for the current workforce and six preceding days. HR has no
-- check-in today, providing a realistic outstanding-attendance count.
WITH RECURSIVE days(days_ago) AS (
    SELECT 6
    UNION ALL
    SELECT days_ago - 1 FROM days WHERE days_ago > 0
)
INSERT INTO attendances (type, employee_id, date, time, latitude, longitude)
SELECT
    0,
    employee.id,
    date('now', 'localtime', printf('-%d days', days.days_ago)),
    CASE employee.nik
        WHEN '001' THEN time('08:04:00', printf('+%d minutes', (6 - days.days_ago) * 2))
        WHEN '002' THEN CASE WHEN days.days_ago IN (0, 3) THEN '09:12:00' ELSE '08:48:00' END
        WHEN '003' THEN '09:05:00'
        ELSE '09:18:00'
    END,
    branch.latitude,
    branch.longitude
FROM days
CROSS JOIN employees AS employee
JOIN branches AS branch
  ON branch.id = COALESCE(employee.branch_id, (SELECT MIN(id) FROM branches))
WHERE employee.nik IN ('001', '002', '003', '004')
  AND NOT (days.days_ago = 0 AND employee.nik = '004')
  AND NOT EXISTS (
      SELECT 1
      FROM attendances AS existing
      WHERE existing.employee_id = employee.id
        AND existing.date = date('now', 'localtime', printf('-%d days', days.days_ago))
        AND existing.type = 0
  );

-- Close out completed historical workdays; leave today's check-ins open.
WITH RECURSIVE days(days_ago) AS (
    SELECT 6
    UNION ALL
    SELECT days_ago - 1 FROM days WHERE days_ago > 0
)
INSERT INTO attendances (type, employee_id, date, time, latitude, longitude)
SELECT
    1,
    employee.id,
    date('now', 'localtime', printf('-%d days', days.days_ago)),
    CASE employee.nik
        WHEN '001' THEN '17:02:00'
        WHEN '002' THEN '17:18:00'
        WHEN '003' THEN '17:00:00'
        ELSE '17:11:00'
    END,
    branch.latitude,
    branch.longitude
FROM days
CROSS JOIN employees AS employee
JOIN branches AS branch
  ON branch.id = COALESCE(employee.branch_id, (SELECT MIN(id) FROM branches))
WHERE days.days_ago > 0
  AND employee.nik IN ('001', '002', '003', '004')
  AND NOT EXISTS (
      SELECT 1
      FROM attendances AS existing
      WHERE existing.employee_id = employee.id
        AND existing.date = date('now', 'localtime', printf('-%d days', days.days_ago))
        AND existing.type = 1
  );

COMMIT;
