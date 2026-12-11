# Thermal System

Thermal System is a practice project for integrating software components across language, process, storage, and network boundaries. A two-dimensional heat conduction problem serves as the computational workload.

The focus is not on building a production thermal simulation package. It is on understanding how a native C++ engine, Python applications, a relational database, and remote communication work together in a complete system.

## Integration objectives

| Area | Exercise |
| --- | --- |
| Native integration | Compile a C++23 engine and expose it to Python with pybind11. |
| Data integration | Associate PNG, CSV, and TXT inputs with simulation runs and results in PostgreSQL. |
| Service integration | Expose database queries, file downloads, and computation through HTTP endpoints. |
| Network integration | Access the engine server across separate networks using WireGuard. |
| Presentation | Retrieve numerical results and display them in Python with Matplotlib. |

The [architecture document](docs/architecture.md) describes the runtime components, database schema, data flow, and network boundaries.

## Repository layout

```text
thermal_system/
    client/
        main.py
    server/
        main.py
        engine/
            bindings.cpp
            solver.cpp
            solver.hpp
        database/
            schema.sql
            seed.py
        storage/
            inputs/
                png/
                csv/
                txt/
            outputs/
    network/
        client.conf
        server.conf
    scripts/
        generate_dataset.py
    tests/
    docs/
        architecture.md
    CMakeLists.txt
    requirements.txt
    vcpkg.json
```

## Development environment

| Component | Configuration |
| --- | --- |
| Platform | Windows x64, Visual Studio |
| Compiler | clang-cl, C++23 |
| Build system | CMake 4.5.1 or later, Ninja |
| Native dependency | pybind11 through vcpkg |
| Python | 3.14 in the current development environment |
| Database | PostgreSQL, TCP 5432 |
| HTTP service | FastAPI and Uvicorn, TCP 522 |

The CMake configuration references standalone vcpkg at `C:/vcpkg`. Native packages are installed in the project's `vcpkg_installed/` directory.

## Local execution

Run commands from the project root in Developer PowerShell.

### Prepare the environment

If the virtual environment has not been created, run `python -m venv .venv`. Install dependencies if they are not already available.

```powershell
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
vcpkg install --triplet x64-windows
```

### Build and load the engine

Select x64 Release in Visual Studio and configure the CMake project. Build the existing Release configuration with:

```powershell
cmake --build out/build/x64-release
$env:PYTHONPATH = "$PWD\out\build\x64-release"
python -c "import thermal_engine; print(thermal_engine.__file__)"
```

The Python extension is compiled before use. A normal Release Python interpreter must not load the Debug extension linked against `python314_d.dll`.

### Prepare the database

Create a database in PostgreSQL and execute `server/database/schema.sql` once against that database. The following connection string uses `thermal` and `postgres` as examples; use the actual database name, role, and password.

```powershell
$env:DATABASE_URL = "postgresql://postgres:PASSWORD@127.0.0.1:5432/thermal"
python server/database/seed.py
```

The seed script registers the existing input files rather than storing their binary contents in PostgreSQL. The sample dataset consists of ten cases and thirty files. Generate it with `python scripts/generate_dataset.py` only if the inputs are missing or need to be regenerated before registration. Ensure `server/storage/outputs/` exists.

### Start the server

```powershell
python -m uvicorn main:app --app-dir server --host 127.0.0.1 --port 522
```

The [API documentation](http://127.0.0.1:522/docs) provides an interactive interface for sending requests. The [health endpoint](http://127.0.0.1:522/api/health) checks database connectivity.

## Run a simulation

Open a second PowerShell terminal at the project root and activate the virtual environment.

```powershell
python client/main.py --url http://127.0.0.1:522/api list
python client/main.py --url http://127.0.0.1:522/api files 1
python client/main.py --url http://127.0.0.1:522/api download 1 geometry.png
python client/main.py --url http://127.0.0.1:522/api run 1 --dt 0.001 --steps 500
python client/main.py --url http://127.0.0.1:522/api view 1
```

The identifiers in these examples are not fixed. Use the dataset and file IDs returned by the listing commands and the result ID returned by the simulation request.

The client displays initial and final temperature fields on a shared color scale, together with maximum and mean temperature over time.

## Remote execution

The next integration boundary is the network. Configure the routed LANs and WireGuard peers using the templates in `network/`. With the VPN active, bind Uvicorn to `10.8.0.1` instead of localhost.

The client already defaults to `http://10.8.0.1:522/api`. PostgreSQL remains accessible only from the server itself under the intended deployment configuration.

## Verification

With the database seeded and the Release extension available:

```powershell
python -m pytest tests/test_solver.py tests/test_database.py
$env:TEST_API_URL = "http://127.0.0.1:522/api"
python -m pytest tests/test_api.py
```

The database test expects the original sample dataset. The API test requires a running server and writes a simulation result. Remote connectivity must be tested separately after VPN and firewall configuration.

The project is a controlled integration exercise, not a public-facing service.
