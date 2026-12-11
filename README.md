# Thermal System

A system integration practice project connecting a C++ computational engine, Python applications, PostgreSQL, HTTP, and VPN networking through a two-dimensional heat conduction problem.

The project covers the complete data lifecycle: registering input files, requesting a simulation remotely, executing native code, storing results, and visualizing the numerical output.

## Technology stack

| Component | Technology |
| --- | --- |
| Computational engine | C++23, pybind11 |
| Build system | CMake, clang-cl, vcpkg |
| HTTP service | FastAPI, Uvicorn |
| Database | PostgreSQL, psycopg |
| Client | Python, Requests, Matplotlib |
| Network | WireGuard |

See [Architecture](docs/architecture.md) for component interfaces, the numerical model, database relationships, and network topology.

## Project layout

```text
client/             Client application and visualization
server/             HTTP service
    engine/         C++ solver and Python bindings
    database/       SQL schema and dataset registration
    storage/        Input files and simulation results
scripts/            Dataset generation
network/            VPN configuration
tests/              Solver and integration tests
docs/               Architecture documentation
```

## Setup

Run the following commands from the project root in Developer PowerShell.

### Dependencies

```powershell
python -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
vcpkg install --triplet x64-windows
```

### Native engine

Use CMake 4.5.1 or later and clang-cl. Configure the x64 Release configuration in Visual Studio, then build:

```powershell
cmake --build out/build/x64-release
$env:PYTHONPATH = "$PWD\out\build\x64-release"
python -c "import thermal_engine"
```

Use a Release extension compatible with the Python interpreter. Adjust the toolchain path in `CMakeLists.txt` if vcpkg is installed elsewhere.

### Database

Create a PostgreSQL database and execute [schema.sql](server/database/schema.sql) against it once.

Set the connection string using the database credentials and register the sample inputs:

```powershell
$env:DATABASE_URL = "postgresql://postgres:PASSWORD@127.0.0.1:5432/thermal"
python server/database/seed.py
```

The supplied dataset contains ten simulation cases, each with a PNG material mask, CSV temperature grid, and TXT parameter file. To recreate the sample inputs before registration, run `python scripts/generate_dataset.py`.

### Start the server

```powershell
python -m uvicorn main:app --app-dir server --host 127.0.0.1 --port 522
```

API documentation: [http://127.0.0.1:522/docs](http://127.0.0.1:522/docs).

## Usage

In a separate terminal with the virtual environment activated:

```powershell
$api = "http://127.0.0.1:522/api"

python client/main.py --url $api list
python client/main.py --url $api files 1
python client/main.py --url $api download 1 geometry.png
python client/main.py --url $api run 1 --dt 0.001 --steps 500
python client/main.py --url $api view 1
```

Use the dataset and file IDs returned by the listing commands, and the result ID returned by the simulation request. The client displays the initial and final temperature fields and their temperature statistics.

## Remote access

Configure the WireGuard peers using the templates in `network/`. Start the HTTP server with `--host 10.8.0.1` once the VPN interface is available.

The client defaults to the VPN endpoint at `http://10.8.0.1:522/api`.

## Tests

With the engine importable, the database seeded, and the HTTP server running:

```powershell
python -m pytest tests/test_solver.py tests/test_database.py
$env:TEST_API_URL = "http://127.0.0.1:522/api"
python -m pytest tests/test_api.py
```

The database test uses the ten-case sample dataset. The API test creates a simulation result.
