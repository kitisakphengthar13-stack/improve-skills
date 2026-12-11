import os
from pathlib import Path
from uuid import uuid4

import numpy as np
from PIL import Image
import psycopg
from psycopg.rows import dict_row
from psycopg.types.json import Jsonb
from fastapi import FastAPI, HTTPException
from fastapi.responses import FileResponse
from pydantic import BaseModel, Field
import thermal_engine

app = FastAPI()
ROOT = Path(__file__).resolve().parent / 'storage'


def connect():
    return psycopg.connect(os.environ['DATABASE_URL'], row_factory=dict_row)


# Simulation request contract.
class RunRequest(BaseModel):
    dataset_id: int
    dt: float = Field(gt=0)
    steps: int = Field(ge=1)


# Database connectivity and dataset discovery.
@app.get('/api/health')
def health():
    with connect() as conn:
        conn.execute('SELECT 1')
    return {'status': 'ok'}


@app.get('/api/datasets')
def datasets():
    with connect() as conn:
        return conn.execute('SELECT * FROM datasets ORDER BY dataset_id').fetchall()


@app.get('/api/datasets/{dataset_id}/files')
def files(dataset_id: int):
    with connect() as conn:
        return conn.execute(
            'SELECT file_id,input_role,storage_path FROM input_files '
            'WHERE dataset_id=%s ORDER BY file_id',
            (dataset_id,)
        ).fetchall()


# Resolve input file IDs to downloadable storage objects.
@app.get('/api/files/{file_id}/download')
def download(file_id: int):
    with connect() as conn:
        row = conn.execute(
            'SELECT storage_path FROM input_files WHERE file_id=%s', (file_id,)
        ).fetchone()
    if row is None:
        raise HTTPException(404, 'Input file not found')
    path = ROOT / row['storage_path']
    return FileResponse(path, filename=path.name)


# Execute a simulation and persist its input-output relationships.
@app.post('/api/simulations', status_code=201)
def simulate(request: RunRequest):
    with connect() as conn:
        rows = conn.execute(
            'SELECT file_id,input_role,storage_path FROM input_files WHERE dataset_id=%s',
            (request.dataset_id,)
        ).fetchall()
        if not rows:
            raise HTTPException(404, 'Dataset has no input files')

        paths = {r['input_role']: ROOT / r['storage_path'] for r in rows}

        # Load the material mask, temperature grid, and physical parameters.
        with Image.open(paths['geometry']) as image:
            mask = np.asarray(image.convert('L')) != 0
        initial = np.loadtxt(paths['temperature'], delimiter=',', ndmin=2)
        if initial.shape != mask.shape:
            raise ValueError('Temperature grid and mask shapes differ')

        p = dict(
            line.split('=', 1)
            for line in paths['parameters'].read_text().splitlines()
            if line.strip()
        )
        if p['boundary'] != 'insulated':
            raise ValueError('Unsupported boundary condition')
        # Thermal diffusivity in m^2/s.
        alpha = float(p['k']) / (float(p['rho']) * float(p['cp']))

        # Pass flattened grids to the native C++ solver.
        try:
            result = thermal_engine.solve(
                mask.astype('uint8').ravel().tolist(),
                initial.ravel().tolist(),
                *mask.shape,
                alpha, float(p['dx']), float(p['dy']), request.dt, request.steps
            )
        except ValueError as exc:
            raise HTTPException(422, str(exc)) from exc

        # Record the run and its input provenance.
        settings = {'dt': request.dt, 'steps': request.steps, 'alpha': alpha, **p}
        run_id = conn.execute(
            'INSERT INTO simulation_runs(dataset_id,solver_version,settings) '
            'VALUES (%s,%s,%s) RETURNING run_id',
            (request.dataset_id, '1.0', Jsonb(settings))
        ).fetchone()['run_id']

        for row in rows:
            conn.execute(
                'INSERT INTO run_inputs VALUES (%s,%s,%s)',
                (request.dataset_id, run_id, row['file_id'])
            )

        # Store the numerical fields separately from the database metadata.
        relative = Path('outputs') / f'{uuid4().hex}.npz'
        metrics = {
            'maximum': result.maximum[-1],
            'mean': result.mean[-1],
            'duration': result.times[-1]
        }

        # Remove the newly written output if the database transaction fails.
        try:
            np.savez_compressed(
                ROOT / relative,
                initial=initial,
                final=np.asarray(result.temperature).reshape(mask.shape),
                mask=mask, times=result.times, maximum=result.maximum, mean=result.mean
            )
            result_id = conn.execute(
                'INSERT INTO results(run_id,storage_path,metrics) '
                'VALUES (%s,%s,%s) RETURNING result_id',
                (run_id, relative.as_posix(), Jsonb(metrics))
            ).fetchone()['result_id']
            conn.commit()
        except Exception:
            (ROOT / relative).unlink(missing_ok=True)
            raise

    return {'run_id': run_id, 'result_id': result_id, 'metrics': metrics}


# Simulation history and result lookup.
@app.get('/api/simulations/{run_id}')
def simulation(run_id: int):
    with connect() as conn:
        row = conn.execute(
            'SELECT * FROM simulation_runs WHERE run_id=%s', (run_id,)
        ).fetchone()
    if row is None:
        raise HTTPException(404, 'Run not found')
    return row


@app.get('/api/simulations/{run_id}/results')
def results(run_id: int):
    with connect() as conn:
        return conn.execute(
            'SELECT result_id,metrics FROM results WHERE run_id=%s', (run_id,)
        ).fetchall()


# Serve the persisted numerical result as an NPZ archive.
@app.get('/api/results/{result_id}/download')
def result_download(result_id: int):
    with connect() as conn:
        row = conn.execute(
            'SELECT storage_path FROM results WHERE result_id=%s', (result_id,)
        ).fetchone()
    if row is None:
        raise HTTPException(404, 'Result not found')
    return FileResponse(ROOT / row['storage_path'], filename=f'result_{result_id}.npz')
