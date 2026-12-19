import os

import psycopg


# Validate the expected fixture counts and input grouping.
def test_seed():
    with psycopg.connect(os.environ['DATABASE_URL']) as conn:
        assert conn.execute('SELECT count(*) FROM datasets').fetchone()[0] == 10
        assert conn.execute('SELECT count(*) FROM input_files').fetchone()[0] == 30
        assert conn.execute(
            'SELECT count(*) FROM (SELECT dataset_id FROM input_files '
            'GROUP BY dataset_id HAVING count(*)=3) AS grouped'
        ).fetchone()[0] == 10
