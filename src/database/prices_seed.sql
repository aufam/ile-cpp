PRAGMA foreign_keys = ON;

BEGIN IMMEDIATE;

-- One starting price list per branch for the current local day.
INSERT INTO price_lists (branch_id, effective_date, created_at, created_by)
SELECT
    branch.id,
    date('now', 'localtime'),
    datetime('now', 'localtime'),
    (SELECT employee.id FROM employees AS employee WHERE employee.role = 2 ORDER BY employee.id LIMIT 1)
FROM branches AS branch
WHERE NOT EXISTS (
    SELECT 1
    FROM price_lists AS existing
    WHERE existing.branch_id = branch.id
      AND existing.effective_date = date('now', 'localtime')
);

-- Illustrative IDR amounts per catalog unit. Each price is tied to a
-- branch-specific daily price-list version.
INSERT INTO prices (price_list_id, item_id, price)
SELECT
    current_list.id,
    item.id,
    CASE item.type
        WHEN 0 THEN CASE WHEN item.purity > 0 THEN CAST(1550000 * item.purity AS INTEGER) ELSE 1550000 END
        WHEN 1 THEN 26000
        WHEN 2 THEN 1240000
        WHEN 3 THEN 910000
        WHEN 4 THEN 6400000
        WHEN 5 THEN 9800000
        WHEN 6 THEN 1900000
        WHEN 7 THEN 335000000
    END
FROM price_lists AS current_list
JOIN (
    SELECT branch_id, MAX(id) AS id
    FROM price_lists
    WHERE effective_date = date('now', 'localtime')
    GROUP BY branch_id
) AS latest
    ON latest.id = current_list.id
CROSS JOIN items AS item
WHERE NOT EXISTS (
    SELECT 1
    FROM prices AS existing
    WHERE existing.price_list_id = current_list.id
      AND existing.item_id = item.id
);

COMMIT;
