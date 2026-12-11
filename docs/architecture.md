# Architecture

## Design context

This project is an exercise in system integration. Heat conduction provides a workload that requires structured inputs, numerical computation, persistent results, and visualization. The architectural boundaries are chosen to expose the interaction between C++, Python, SQL, HTTP, and VPN networking.

## 1. Runtime components

```mermaid
%%{init: {"theme": "neutral", "flowchart": {"curve": "linear"}}}%%
flowchart TB
    client["Client process<br/>Python CLI and Matplotlib"]
    subgraph server["Engine server"]
        api["Server process<br/>FastAPI and Uvicorn"]
        engine["Native extension<br/>C++23 and pybind11"]
        db[("PostgreSQL<br/>Metadata and relationships")]
        storage["Filesystem<br/>Input and output files"]
        api -->|Native function call| engine
        api -->|SQL| db
        api -->|File I/O| storage
    end
    client -->|HTTP TCP 522| api
```

Each connection denotes an interface initiated by the upstream component. Responses travel through the same interfaces and are not drawn as additional arrows.

Python coordinates the application. The C++ extension performs the numerical work inside the server process, without a separate executable or HTTP service. PostgreSQL manages identifiers, relationships, and run metadata; files remain in the filesystem.

## 2. Data contract

A dataset is the collection of inputs required by one simulation case. The sample generator produces ten cases, each containing three files on a common 256 x 256 grid.

| Role | Example file | Meaning |
| --- | --- | --- |
| geometry | `geometry_001.png` | Binary material mask; nonzero pixels are active cells. |
| temperature | `temperature_001.csv` | Initial temperature in degrees Celsius at each grid cell. |
| parameters | `parameters_001.txt` | Uniform material properties, grid spacing, and boundary condition. |

The grid dimensions must agree. The sample dimensions and number of cases are not limits imposed by the C++ solver or database.

The parameter file supplies thermal conductivity `k`, density `rho`, specific heat `cp`, spacing `dx` and `dy`, and the boundary type. Physical parameters use SI units.

## 3. Computational interface

The solver integrates the transient two-dimensional heat equation with an explicit finite difference scheme:

```text
dT/dt = alpha * (d2T/dx2 + d2T/dy2)

alpha = k / (rho * cp)
rx = alpha * dt / dx^2
ry = alpha * dt / dy^2

Stability condition: rx + ry <= 0.5
```

The numerical update uses a five-point stencil and separate buffers for successive time steps. Insulated boundaries prevent heat exchange at the outside of the material and around internal voids.

The Python server loads the source files and passes the flattened material mask and temperature grid, dimensions, physical coefficients, time step, and step count to `thermal_engine.solve()`. The binding converts Python lists to C++ vectors and releases the GIL during computation.

The returned object contains the final temperature field and the time series of maximum and mean temperatures. The statistics exclude cells outside the material mask.

## 4. Execution and persistence

```mermaid
%%{init: {"theme": "neutral", "flowchart": {"curve": "linear"}}}%%
flowchart TB
    request["Client submits dataset_id, dt, steps"]
    query["Server queries input_files"]
    load["Server reads and validates input grids"]
    solve["C++ engine computes temperature"]
    output["Server saves numerical NPZ output"]
    commit["PostgreSQL commits run, input links, and result"]
    response["Client receives run_id and result_id"]

    request --> query --> load --> solve --> output --> commit --> response
```

The simulation request is synchronous. Run metadata and input links are inserted before the output file is written, but are committed only after the result metadata is recorded.

A later download request uses the result ID to resolve the stored file path. Python loads the NPZ archive and displays the temperature fields and time series. The archive contains `initial`, `final`, `mask`, `times`, `maximum`, and `mean`.

If output persistence raises an exception, the server attempts to delete the newly created archive. The filesystem and PostgreSQL do not share a single atomic transaction.

## 5. Relational model

The database links input identity to execution history and output identity. A dataset can be used by multiple simulation runs, and each run records the files actually used.

```mermaid
%%{init: {"theme": "neutral"}}%%
erDiagram
    direction TB

    datasets {
        BIGINT dataset_id PK
        TEXT name UK
    }

    input_files {
        BIGINT file_id PK
        BIGINT dataset_id FK
        TEXT input_role
        TEXT storage_path UK
    }

    simulation_runs {
        BIGINT run_id PK
        BIGINT dataset_id FK
        TEXT solver_version
        JSONB settings
        TIMESTAMPTZ created_at
    }

    run_inputs {
        BIGINT run_id PK, FK
        BIGINT file_id PK, FK
        BIGINT dataset_id FK
    }

    results {
        BIGINT result_id PK
        BIGINT run_id FK
        TEXT storage_path UK
        JSONB metrics
    }

    datasets ||..o{ input_files : contains
    datasets ||..o{ simulation_runs : has
    input_files ||--o{ run_inputs : "referenced by"
    simulation_runs ||--o{ run_inputs : uses
    simulation_runs ||..o{ results : produces
```

| Constraint | Purpose |
| --- | --- |
| `input_files(dataset_id, input_role)` | Allows one registered file per input role in each dataset. |
| `run_inputs(run_id, file_id)` | Prevents duplicate links between a run and an input file. |
| Composite foreign keys in `run_inputs` | Ensure the run and input belong to the same dataset. |
| Unique storage paths | Prevent duplicate registrations of the same stored path within each file table. |

The ER diagram shows the cardinalities permitted by the schema, not the number of rows created by a particular simulation. The current API writes one result archive per successful run. The schema permits multiple results per run.

Input references identify files by ID and path. They do not record a content hash, so inputs must remain unchanged after registration for historical runs to remain reproducible.

## 6. Network deployment

Local execution uses loopback and does not require VPN access. The remote deployment exercise places client and server on separate routed LANs.

```mermaid
%%{init: {"theme": "neutral", "flowchart": {"curve": "linear"}}}%%
flowchart LR
    client["Client<br/>LAN 192.168.10.10<br/>VPN 10.8.0.2"]
    router["Routed network<br/>WireGuard UDP 51820"]
    server["Engine server<br/>LAN 192.168.20.10<br/>VPN 10.8.0.1"]

    client --- router --- server
```

The encrypted WireGuard tunnel runs over the routed network. HTTP requests are addressed to the server's VPN IP, not to the router. The addresses above describe the example deployment, not detected addresses on the current host.

| Interface | Endpoint | Access |
| --- | --- | --- |
| WireGuard | 192.168.20.10:51820 UDP | Routed network |
| HTTP API, remote | 10.8.0.1:522 TCP | VPN peer |
| HTTP API, local | 127.0.0.1:522 TCP | Server loopback |
| PostgreSQL | 127.0.0.1:5432 TCP | Server loopback |

The server binds HTTP to either the loopback or VPN interface, depending on the deployment. The intended firewall policy restricts remote HTTP access to the VPN and prevents direct remote database access.

The repository contains peer configuration templates. Routing, actual peer keys, interface addresses, and firewall rules require separate configuration.

## 7. HTTP contract

| Method | Route | Response |
| --- | --- | --- |
| GET | `/api/health` | Database connectivity status |
| GET | `/api/datasets` | Dataset records |
| GET | `/api/datasets/{dataset_id}/files` | Input file metadata |
| GET | `/api/files/{file_id}/download` | Input file content |
| POST | `/api/simulations` | Run ID, result ID, and metrics |
| GET | `/api/simulations/{run_id}` | Run metadata |
| GET | `/api/simulations/{run_id}/results` | Result metadata |
| GET | `/api/results/{result_id}/download` | Numerical NPZ archive |

The simulation request accepts `dataset_id`, `dt`, and `steps`. It returns HTTP 201 on success. Invalid solver parameters caught by the server produce HTTP 422, while missing input or result references produce HTTP 404.

## 8. Integration boundaries

The current implementation has no asynchronous job queue, application-level authentication, dataset pagination, or runtime resource limits. It assumes trusted clients and immutable input files.

The integration exercise is complete only when the native module loads successfully, SQL queries resolve the registered data, HTTP transfers return the expected files, simulation results are persisted and visualized, and remote access works through the configured VPN. These are verification objectives, not claims that every deployment test has already passed.
