-- 1. Trace inspection back to product, lot and operator.
SELECT i.inspection_code, l.lot_code, p.product_name, o.operator_name, i.result
FROM qc_demo.inspections i
JOIN qc_demo.lots l USING (lot_code)
JOIN qc_demo.products p USING (product_code)
JOIN qc_demo.operators o USING (operator_code)
ORDER BY i.inspection_code;

-- 2. Include inspections without defects or notes.
SELECT i.inspection_code, i.result, d.description, f.quantity, n.note
FROM qc_demo.inspections i
LEFT JOIN qc_demo.findings f USING (inspection_code)
LEFT JOIN qc_demo.defect_types d USING (defect_code)
LEFT JOIN qc_demo.inspection_notes n USING (inspection_code)
ORDER BY i.inspection_code, d.defect_code;

-- 3. Calculate NG rate from inspection samples, not total produced units.
SELECT l.lot_code, COUNT(*) AS samples,
       SUM(CASE WHEN i.result = 'NG' THEN 1 ELSE 0 END) AS ng_samples,
       ROUND(100.0 * AVG(CASE WHEN i.result = 'NG' THEN 1 ELSE 0 END), 2) AS ng_percent
FROM qc_demo.lots l JOIN qc_demo.inspections i USING (lot_code)
GROUP BY l.lot_code ORDER BY l.lot_code;
