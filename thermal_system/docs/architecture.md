# System Architecture

## Runtime architecture

```mermaid
%%{init: {"theme": "neutral", "flowchart": {"curve": "linear"}}}%%
flowchart TB
    Client["Python Client<br/>Requests and Matplotlib"]

    subgraph Host["Server Host"]
        subgraph Process["Python Server Process"]
            API["FastAPI"]
            Binding["pybind11"]
            Engine["C++ Thermal Engine"]
        end

        Database[("PostgreSQL")]
        Storage[("File Storage")]
    end

    HTTP["HTTP"]
    PyCall["Python Call"]
    NativeCall["Native Call"]
    SQL["SQL"]
    FileIO["File I/O"]

    Client --> HTTP --> API
    API --> PyCall --> Binding
    Binding --> NativeCall --> Engine
    API --> SQL --> Database
    API --> FileIO --> Storage
```

The Python server coordinates database access, file operations, and numerical computation. The C++ engine runs within the Python server process through pybind11. The client communicates with the server through HTTP.

| Interface | Data exchanged |
| --- | --- |
| HTTP | JSON requests, responses, and binary files |
| SQL | Dataset references, simulation settings, and result metadata |
| pybind11 | Numerical inputs and simulation results |
| File I/O | PNG, CSV, TXT, and NPZ files |

## Input data

Each dataset contains three related input files representing a thermal simulation case.

| Role | Format | Content |
| --- | --- | --- |
| Geometry | PNG | Material mask |
| Temperature | CSV | Initial temperature field in degrees Celsius |
| Parameters | TXT | Material properties and simulation parameters |

The sample dataset consists of ten cases with 256 x 256 grids. Geometry and temperature grids must have matching dimensions.

Nonzero pixels in the geometry mask represent material cells. Zero-valued pixels represent regions outside the material.

### Physical parameters

| Parameter | Description | Unit |
| --- | --- | --- |
| k | Thermal conductivity | W/(m K) |
| rho | Material density | kg/m³ |
| cp | Specific heat capacity | J/(kg K) |
| dx | Horizontal grid spacing | m |
| dy | Vertical grid spacing | m |
| dt | Simulation time step | s |
| steps | Number of time steps | Dimensionless |

## Numerical model

The C++ engine solves transient two-dimensional heat conduction using an explicit finite difference method.

### Governing equation

```text
∂T/∂t = α(∂²T/∂x² + ∂²T/∂y²)

α = k / (ρ cp)
```

The numerical method approximates spatial derivatives using a five-point stencil.

```text
                    T(i-1,j)
                        |
                        |
    T(i,j-1) ------- T(i,j) ------- T(i,j+1)
                        |
                        |
                    T(i+1,j)
```

### Finite difference update

```text
T_next(i,j) = T(i,j)
    + rx * [T(i,j-1) - 2T(i,j) + T(i,j+1)]
    + ry * [T(i-1,j) - 2T(i,j) + T(i+1,j)]
```

### Numerical stability

```text
rx = α * dt / dx²
ry = α * dt / dy²

rx + ry <= 0.5
```

The solver rejects time steps that violate the stability condition.

Separate temperature buffers preserve the previous temperature field during each update. External boundaries and internal voids are insulated by substituting the current cell temperature for missing neighboring cells.

Maximum and mean temperatures are calculated over active material cells at every time step, including the initial state.

## Simulation lifecycle

```mermaid
%%{init: {"theme": "neutral"}}%%
sequenceDiagram
    participant Client as Python Client
    participant API as FastAPI
    participant DB as PostgreSQL
    participant FS as File Storage
    participant Engine as C++ Engine

    Client->>API: POST /api/simulations
    API->>DB: Query input references
    DB-->>API: File identifiers and paths
    API->>FS: Load input files
    FS-->>API: Geometry, temperature, parameters
    API->>Engine: Execute thermal_engine.solve()
    Engine-->>API: Numerical results
    API->>DB: Insert simulation run and input references
    API->>FS: Write NPZ archive
    API->>DB: Insert result metadata and commit
    API-->>Client: HTTP 201 with result metadata
```

The server converts the input grids into flattened Python lists. pybind11 converts these lists into C++ vectors and releases the Python GIL during numerical computation.

The simulation executes synchronously. Database records are committed after the output archive has been written. If output persistence or transaction commit fails, the server attempts to remove the generated archive.

### Output data

Simulation results are stored as compressed NumPy archives under `server/storage/outputs/`.

| Field | Content |
| --- | --- |
| initial | Initial temperature grid |
| final | Final temperature grid |
| mask | Material mask |
| times | Simulation timestamps |
| maximum | Maximum material temperature at each time step |
| mean | Mean material temperature at each time step |

The client retrieves the archive using its result ID and displays the temperature fields and temperature history with Matplotlib.

## Relational model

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
    input_files ||--o{ run_inputs : references
    simulation_runs ||--o{ run_inputs : uses
    simulation_runs ||..o{ results : produces
```

PostgreSQL maintains the relationships between datasets, input files, simulation runs, and results. The actual input and output files remain in the filesystem.

The `run_inputs` junction table records the input files used by each simulation. Composite foreign keys prevent a simulation from referencing files belonging to another dataset.

### Database constraints

| Table | Constraint |
| --- | --- |
| input_files | UNIQUE (dataset_id, input_role) |
| input_files | UNIQUE (dataset_id, file_id) |
| simulation_runs | UNIQUE (dataset_id, run_id) |
| run_inputs | PRIMARY KEY (run_id, file_id) |

| Composite foreign key | Referenced key |
| --- | --- |
| run_inputs(dataset_id, run_id) | simulation_runs(dataset_id, run_id) |
| run_inputs(dataset_id, file_id) | input_files(dataset_id, file_id) |

A dataset can be reused across multiple simulation runs. Each successful simulation request creates one result archive.

Input files must remain unchanged after registration to preserve the relationship between historical simulations and their source data.

## Network architecture

The remote deployment connects client and server hosts located on separate routed private networks. WireGuard provides an encrypted connection between the hosts.

```mermaid
%%{init: {"theme": "neutral", "flowchart": {"curve": "linear"}}}%%
flowchart LR
    subgraph ClientLAN["Client Network"]
        Client["Client Host<br/>192.168.10.10"]
    end

    Router["Router"]

    subgraph ServerLAN["Server Network"]
        Server["Server Host<br/>192.168.20.10"]
    end

    Client ---|192.168.10.0/24| Router
    Router ---|192.168.20.0/24| Server
```

### VPN communication

```mermaid
%%{init: {"theme": "neutral", "flowchart": {"curve": "linear"}}}%%
flowchart LR
    subgraph ClientHost["Client Host"]
        Client["Python Client"]
        ClientVPN["WireGuard<br/>10.8.0.2"]
    end

    subgraph ServerHost["Server Host"]
        ServerVPN["WireGuard<br/>10.8.0.1"]
        API["FastAPI<br/>TCP 522"]
        Database[("PostgreSQL<br/>TCP 5432")]
    end

    Client -->|HTTP| ClientVPN
    ClientVPN -->|Encrypted UDP 51820| ServerVPN
    ServerVPN -->|HTTP| API
    API -->|SQL| Database
```

### Service endpoints

| Service | Address | Protocol |
| --- | --- | --- |
| WireGuard | 192.168.20.10:51820 | UDP |
| Remote HTTP | 10.8.0.1:522 | TCP |
| Local HTTP | 127.0.0.1:522 | TCP |
| PostgreSQL | 127.0.0.1:5432 | TCP |

Local execution binds the HTTP service to loopback. Remote execution binds it to the server's WireGuard interface.

The intended network configuration permits HTTP access through the VPN while restricting PostgreSQL access to the server host.

WireGuard peer configuration templates are provided in `network/`.

## HTTP interface

| Method | Endpoint | Response |
| --- | --- | --- |
| GET | `/api/health` | Database connectivity status |
| GET | `/api/datasets` | Dataset records |
| GET | `/api/datasets/{dataset_id}/files` | Input file metadata |
| GET | `/api/files/{file_id}/download` | Input file |
| POST | `/api/simulations` | Simulation result metadata |
| GET | `/api/simulations/{run_id}` | Simulation run metadata |
| GET | `/api/simulations/{run_id}/results` | Result records |
| GET | `/api/results/{result_id}/download` | NPZ archive |

### Simulation request

```http
POST /api/simulations
Content-Type: application/json
```

```json
{
    "dataset_id": 1,
    "dt": 0.001,
    "steps": 500
}
```

### Simulation response

The server returns HTTP 201 with the following structure:

```text
run_id
result_id
metrics
    maximum
    mean
    duration
```

### Error responses

| Status | Condition |
| --- | --- |
| 404 | Requested dataset inputs, files, runs, or results are unavailable |
| 422 | Request validation fails or the solver rejects its input parameters |

## System constraints

The service executes simulations synchronously and assumes trusted clients within a controlled network. Application-level authentication, background job scheduling, and computational resource quotas are not implemented.