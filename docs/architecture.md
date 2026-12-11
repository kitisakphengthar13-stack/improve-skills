# System Architecture

## Runtime architecture

```mermaid
%%{init: {"theme":"neutral","flowchart":{"curve":"linear"}}}%%
flowchart TB
    Client["Client process<br/>Python and Matplotlib"]
    subgraph Host["Engine server"]
        subgraph Process["Python server process"]
            API["FastAPI"]
            Engine["C++ thermal engine"]
            API -->|pybind11| Engine
        end
        DB[("PostgreSQL")]
        FS["Input and output storage"]
        API -->|SQL| DB
        API -->|File I/O| FS
    end
    Client -->|HTTP| API
```

The Python server coordinates database queries, file access, and native computation. The C++ engine is loaded into the server process as a compiled Python extension. Clients access the system exclusively through the HTTP interface.

| Interface | Data exchanged |
| --- | --- |
| HTTP | JSON requests and responses, binary file transfers |
| SQL | Dataset identifiers, file references, run settings, and result metrics |
| pybind11 | Material mask, temperature grid, physical coefficients, and numerical results |
| Filesystem | PNG, CSV, TXT, and NPZ files |

## Input data

Each dataset associates three input roles with a common simulation case.

| Role | Format | Content |
| --- | --- | --- |
| Geometry | PNG | Material mask; nonzero pixels represent active cells |
| Temperature | CSV | Initial temperature at each grid cell, in degrees Celsius |
| Parameters | TXT | Thermal conductivity, density, specific heat, grid spacing, and boundary condition |

The sample dataset contains ten cases with 256 x 256 grids. Geometry and temperature dimensions must match. Physical parameters use SI units.

## Numerical model

The engine solves transient heat conduction in a material with uniform thermal properties and insulated boundaries.

$$
\frac{\partial T}{\partial t}
= \alpha\left(\frac{\partial^2 T}{\partial x^2}
+ \frac{\partial^2 T}{\partial y^2}\right),
\qquad \alpha = \frac{k}{\rho c_p}
$$

The explicit finite difference update uses the temperature field from the previous time step:

$$
T_{i,j}^{n+1}=T_{i,j}^{n}
+r_x(T_{i,j-1}^{n}-2T_{i,j}^{n}+T_{i,j+1}^{n})
+r_y(T_{i-1,j}^{n}-2T_{i,j}^{n}+T_{i+1,j}^{n})
$$

$$
r_x=\frac{\alpha\Delta t}{\Delta x^2},
\qquad
r_y=\frac{\alpha\Delta t}{\Delta y^2},
\qquad r_x+r_y\leq\frac{1}{2}
$$

The solver uses separate temperature buffers and rejects unstable time steps. Missing neighbors at external boundaries and internal voids contribute zero heat flux. Maximum and mean temperatures are evaluated over active material cells only.

## Simulation lifecycle

```mermaid
%%{init: {"theme":"neutral"}}%%
sequenceDiagram
    participant C as Python client
    participant S as FastAPI
    participant D as PostgreSQL
    participant F as Storage
    participant E as C++ engine

    C->>S: POST /api/simulations
    S->>D: Select input references
    D-->>S: File IDs and paths
    S->>F: Read PNG, CSV, TXT
    F-->>S: Input data
    S->>E: solve()
    E-->>S: Temperature field and statistics
    S->>D: Insert run and input links
    S->>F: Save NPZ archive
    S->>D: Insert result and commit
    S-->>C: Run ID, result ID, metrics
```

Python converts the input grids to flattened lists before invoking the native extension. pybind11 converts the lists to C++ vectors and releases the GIL during numerical computation.

The simulation runs synchronously. The database records are committed after the output archive is written. If output persistence fails, the server attempts to remove the newly written file. Database and filesystem operations are not a single atomic transaction.

The client retrieves the NPZ archive in a separate HTTP request. It contains the initial and final fields, material mask, simulation times, maximum temperatures, and mean temperatures.

## Relational model

```mermaid
%%{init: {"theme":"neutral"}}%%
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
    input_files ||--o{ run_inputs : references
    simulation_runs ||--o{ run_inputs : uses
    simulation_runs ||..o{ results : produces
```

The junction table `run_inputs` records which input files were used in each simulation. The primary key is `(run_id, file_id)`. Two composite foreign keys enforce dataset consistency:

| Foreign key | Referenced key |
| --- | --- |
| `(dataset_id, run_id)` | `simulation_runs(dataset_id, run_id)` |
| `(dataset_id, file_id)` | `input_files(dataset_id, file_id)` |

The corresponding referenced pairs are unique, and `input_files(dataset_id, input_role)` is unique. Each successful API execution creates one result archive. Source files are assumed immutable after registration.

## Network architecture

```mermaid
%%{init: {"theme":"neutral","flowchart":{"curve":"linear"}}}%%
flowchart LR
    subgraph ClientLAN["Client LAN"]
        C["Client host<br/>192.168.10.10"]
        CV["WireGuard<br/>10.8.0.2"]
        C --- CV
    end
    R["Routed network"]
    subgraph ServerLAN["Server LAN"]
        SV["WireGuard<br/>10.8.0.1"]
        S["HTTP API<br/>TCP 522"]
        SV --- S
    end
    CV --- R --- SV
```

WireGuard carries HTTP traffic between the two private networks over UDP port 51820. The server's underlying network address is 192.168.20.10 in the example topology.

| Service | Bind address |
| --- | --- |
| HTTP, local | 127.0.0.1:522 |
| HTTP, VPN | 10.8.0.1:522 |
| PostgreSQL | 127.0.0.1:5432 |

The two HTTP bindings are alternatives. Remote access requires reachable WireGuard peers and firewall rules allowing HTTP through the tunnel while keeping PostgreSQL private.

## HTTP interface

| Method | Endpoint | Response |
| --- | --- | --- |
| GET | `/api/health` | Connectivity status |
| GET | `/api/datasets` | Dataset records |
| GET | `/api/datasets/{dataset_id}/files` | Input metadata |
| GET | `/api/files/{file_id}/download` | Input file |
| POST | `/api/simulations` | Run ID, result ID, metrics |
| GET | `/api/simulations/{run_id}` | Run metadata |
| GET | `/api/simulations/{run_id}/results` | Result metadata |
| GET | `/api/results/{result_id}/download` | NPZ archive |

The simulation request contains `dataset_id`, `dt`, and `steps`. Successful execution returns HTTP 201. Invalid solver parameters return HTTP 422 when caught by the server. Missing file or run references return HTTP 404.

The service assumes trusted clients. Application authentication, background job scheduling, and resource quotas are not implemented.
