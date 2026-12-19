-- Input dataset catalog.
CREATE TABLE datasets (
    dataset_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name TEXT NOT NULL UNIQUE
);

CREATE TABLE input_files (
    file_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    dataset_id BIGINT NOT NULL REFERENCES datasets,
    input_role TEXT NOT NULL,
    storage_path TEXT NOT NULL UNIQUE,
    UNIQUE (dataset_id, input_role),
    UNIQUE (dataset_id, file_id)
);

-- Execution history and solver settings.
CREATE TABLE simulation_runs (
    run_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    dataset_id BIGINT NOT NULL REFERENCES datasets,
    solver_version TEXT NOT NULL,
    settings JSONB NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    UNIQUE (dataset_id, run_id)
);

-- Track the exact input files used by each run within the same dataset.
CREATE TABLE run_inputs (
    dataset_id BIGINT NOT NULL,
    run_id BIGINT NOT NULL,
    file_id BIGINT NOT NULL,
    PRIMARY KEY (run_id, file_id),
    FOREIGN KEY (dataset_id, run_id) REFERENCES simulation_runs(dataset_id, run_id),
    FOREIGN KEY (dataset_id, file_id) REFERENCES input_files(dataset_id, file_id)
);

-- Output file locations and numerical summary metrics.
CREATE TABLE results (
    result_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    run_id BIGINT NOT NULL REFERENCES simulation_runs,
    storage_path TEXT NOT NULL UNIQUE,
    metrics JSONB NOT NULL
);

-- Index foreign keys used in run and result lookups.
CREATE INDEX ON simulation_runs(dataset_id);
CREATE INDEX ON results(run_id);
