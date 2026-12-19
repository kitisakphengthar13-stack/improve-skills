from pathlib import Path

import numpy as np
from PIL import Image

root = Path(__file__).resolve().parents[1] / 'server/storage/inputs'


def generate():
    for kind in ('png', 'csv', 'txt'):
        (root / kind).mkdir(parents=True, exist_ok=True)

    y, x = np.indices((256, 256))
    for i in range(1, 11):
        tag = f'{i:03}'

        # Circular material domain with an internal void.
        mask = (
            ((x - 128)**2 + (y - 128)**2 < (112 - i * 2)**2)
            & ((x - (65 + i * 4))**2 + (y - 90)**2 > (12 + i)**2)
        )
        # Gaussian initial temperature field over the material domain.
        t = np.where(
            mask,
            25 + 75 * np.exp(-((x - (90 + i * 5))**2 + (y - 140)**2) / (2 * 18**2)),
            25
        )

        # Export aligned geometry and temperature grids with material properties.
        Image.fromarray(mask.astype('uint8') * 255).save(root / 'png' / f'geometry_{tag}.png')
        np.savetxt(root / 'csv' / f'temperature_{tag}.csv', t, delimiter=',', fmt='%.9f')
        (root / 'txt' / f'parameters_{tag}.txt').write_text(
            'k=205\nrho=2700\ncp=900\ndx=0.001\ndy=0.001\nboundary=insulated\n',
            encoding='utf-8'
        )


if __name__ == '__main__':
    generate()
