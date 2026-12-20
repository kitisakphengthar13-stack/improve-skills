-- Initial import only. Execute 01_schema.sql first in a new database.
-- INSERT statements are a snapshot of the original files in raw/.
-- No Python or external file access is required. Raw file edits do not update the database.
-- After import, run 03_queries.sql one query at a time.
BEGIN;
SET search_path TO qc_demo;

-- Source: master_data.xlsx / products
INSERT INTO products VALUES
    ('P01', 'Carton A', 'BOX'),
    ('P02', 'Carton B', 'BOX'),
    ('P03', 'Label C', 'LABEL');

-- Source: master_data.xlsx / operators
INSERT INTO operators VALUES
    ('E01', 'Anan'),
    ('E02', 'Mali'),
    ('E03', 'Narin');

-- Source: defects.json / defect_types
INSERT INTO defect_types VALUES
    ('D01', 'Missing ink'),
    ('D02', 'Registration shift'),
    ('D03', 'Smudge');

-- Source: lots.csv
INSERT INTO lots VALUES
    ('L001', 'P01', '2026-11-20', 100),
    ('L002', 'P02', '2026-11-21', 120),
    ('L003', 'P01', '2026-11-22', 80),
    ('L004', 'P03', '2026-11-23', 150);

-- Source: inspections.csv
INSERT INTO inspections VALUES
    ('I001', 'L001', 'E01', '2026-11-20 08:00:00', 'OK'),
    ('I002', 'L001', 'E02', '2026-11-20 09:00:00', 'OK'),
    ('I003', 'L001', 'E03', '2026-11-20 10:00:00', 'NG'),
    ('I004', 'L001', 'E01', '2026-11-20 11:00:00', 'OK'),
    ('I005', 'L002', 'E02', '2026-11-21 08:00:00', 'OK'),
    ('I006', 'L002', 'E03', '2026-11-21 09:00:00', 'NG'),
    ('I007', 'L002', 'E01', '2026-11-21 10:00:00', 'OK'),
    ('I008', 'L002', 'E02', '2026-11-21 11:00:00', 'OK'),
    ('I009', 'L003', 'E03', '2026-11-22 08:00:00', 'NG'),
    ('I010', 'L003', 'E01', '2026-11-22 09:00:00', 'OK'),
    ('I011', 'L003', 'E02', '2026-11-22 10:00:00', 'OK'),
    ('I012', 'L003', 'E03', '2026-11-22 11:00:00', 'NG'),
    ('I013', 'L004', 'E01', '2026-11-23 08:00:00', 'OK'),
    ('I014', 'L004', 'E02', '2026-11-23 09:00:00', 'OK'),
    ('I015', 'L004', 'E03', '2026-11-23 10:00:00', 'NG'),
    ('I016', 'L004', 'E01', '2026-11-23 11:00:00', 'OK');

-- Source: defects.json / findings
INSERT INTO findings VALUES
    ('I003', 'D01', 1),
    ('I006', 'D02', 1),
    ('I009', 'D03', 1),
    ('I012', 'D01', 1),
    ('I012', 'D02', 2),
    ('I015', 'D02', 1);

-- Source: inspection_notes.txt
INSERT INTO inspection_notes VALUES
    ('I003', 'Ink missing near edge'),
    ('I012', 'Two defect types observed'),
    ('I016', 'Final sample accepted');
COMMIT;
