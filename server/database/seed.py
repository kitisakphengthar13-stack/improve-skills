import os
from pathlib import Path

import psycopg

root = Path(__file__).resolve().parents[1] / 'storage'

# Register each complete input set in a single database transaction.
with psycopg.connect(os.environ['DATABASE_URL']) as conn:
    for image in sorted((root / 'inputs/png').glob('geometry_*.png')):
        tag = image.stem.removeprefix('geometry_')
        # Associate geometry, temperature, and parameters by their shared case ID.
        paths = {
            'geometry': image,
            'temperature': root / 'inputs/csv' / f'temperature_{tag}.csv',
            'parameters': root / 'inputs/txt' / f'parameters_{tag}.txt'
        }
        for path in paths.values():
            if not path.is_file():
                raise FileNotFoundError(path)

        # Reuse the dataset ID when the case has already been registered.
        dataset_id = conn.execute(
            'INSERT INTO datasets(name) VALUES (%s) ON CONFLICT(name) '
            'DO UPDATE SET name=EXCLUDED.name RETURNING dataset_id',
            (f'case_{tag}',)
        ).fetchone()[0]

        for role, path in paths.items():
            conn.execute(
                'INSERT INTO input_files(dataset_id,input_role,storage_path) '
                'VALUES (%s,%s,%s) ON CONFLICT(dataset_id,input_role) DO NOTHING',
                (dataset_id, role, path.relative_to(root).as_posix())
            )
