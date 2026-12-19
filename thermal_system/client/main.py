import argparse
from pathlib import Path

import requests
import numpy as np
import matplotlib.pyplot as plt

# Command-line interface for the remote thermal engine.
parser = argparse.ArgumentParser()
parser.add_argument('--url', default='http://10.8.0.1:522/api')
sub = parser.add_subparsers(dest='command', required=True)

sub.add_parser('list')

f = sub.add_parser('files')
f.add_argument('dataset_id', type=int)

d = sub.add_parser('download')
d.add_argument('file_id', type=int)
d.add_argument('destination', type=Path)

r = sub.add_parser('run')
r.add_argument('dataset_id', type=int)
r.add_argument('--dt', type=float, required=True)
r.add_argument('--steps', type=int, required=True)

v = sub.add_parser('view')
v.add_argument('result_id', type=int)

args = parser.parse_args()


# HTTP requests and streamed file transfers.
def get(path):
    response = requests.get(args.url + path)
    response.raise_for_status()
    return response


def download(path, destination):
    with requests.get(args.url + path, stream=True) as response:
        response.raise_for_status()
        with destination.open('wb') as out:
            for chunk in response.iter_content(chunk_size=65536):
                out.write(chunk)


if args.command == 'list':
    print(get('/datasets').json())
elif args.command == 'files':
    print(get(f'/datasets/{args.dataset_id}/files').json())
elif args.command == 'download':
    download(f'/files/{args.file_id}/download', args.destination)
elif args.command == 'run':
    # Submit a simulation using the selected dataset and time settings.
    response = requests.post(
        args.url + '/simulations',
        json={'dataset_id': args.dataset_id, 'dt': args.dt, 'steps': args.steps}
    )
    response.raise_for_status()
    print(response.json())
elif args.command == 'view':
    # Download and visualize the stored simulation output.
    path = Path(f'result_{args.result_id}.npz')
    download(f'/results/{args.result_id}/download', path)

    with np.load(path) as data:
        mask = data['mask']
        initial = np.ma.masked_where(~mask, data['initial'])
        final = np.ma.masked_where(~mask, data['final'])

        fig, axes = plt.subplots(1, 2, layout='constrained')
        # Use a shared temperature scale for both heatmaps.
        lo, hi = initial.min(), initial.max()
        for ax, field, title in zip(axes, [initial, final], ['Initial', 'Final']):
            im = ax.imshow(field, vmin=lo, vmax=hi, cmap='inferno')
            ax.set_title(title)
        fig.colorbar(im, ax=axes, label='Temperature (°C)')

        # Temperature history over the simulation interval.
        plt.figure()
        plt.plot(data['times'], data['maximum'], label='Maximum')
        plt.plot(data['times'], data['mean'], label='Mean')
        plt.xlabel('Time (s)')
        plt.ylabel('Temperature (°C)')
        plt.legend()
        plt.show()
