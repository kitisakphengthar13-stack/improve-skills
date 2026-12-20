-- PostgreSQL: create a dedicated schema in an existing database.
BEGIN;
CREATE SCHEMA qc_demo;
SET search_path TO qc_demo;
-- Independent master tables, then dependent tables.
CREATE TABLE products (
    product_code TEXT PRIMARY KEY,
    product_name TEXT NOT NULL,
    product_type TEXT NOT NULL
);
CREATE TABLE operators (
    operator_code TEXT PRIMARY KEY,
    operator_name TEXT NOT NULL
);
CREATE TABLE defect_types (
    defect_code TEXT PRIMARY KEY,
    description TEXT NOT NULL
);
CREATE TABLE lots (
    lot_code TEXT PRIMARY KEY,
    product_code TEXT NOT NULL REFERENCES products(product_code),
    production_date DATE NOT NULL,
    quantity INTEGER NOT NULL CHECK (quantity > 0)
);
CREATE TABLE inspections (
    inspection_code TEXT PRIMARY KEY,
    lot_code TEXT NOT NULL REFERENCES lots(lot_code),
    operator_code TEXT NOT NULL REFERENCES operators(operator_code),
    inspected_at TIMESTAMP NOT NULL,
    result TEXT NOT NULL CHECK (result IN ('OK', 'NG'))
);
-- Junction table: many inspections can share many defect types.
CREATE TABLE findings (
    inspection_code TEXT REFERENCES inspections(inspection_code),
    defect_code TEXT REFERENCES defect_types(defect_code),
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    PRIMARY KEY (inspection_code, defect_code)
);
CREATE TABLE inspection_notes (
    inspection_code TEXT PRIMARY KEY REFERENCES inspections(inspection_code),
    note TEXT NOT NULL
);
COMMIT;
