import os

import requests


# Verify dataset discovery, simulation execution, and result download.
def test_api():
    url = os.environ['TEST_API_URL']
    response = requests.get(url + '/health')
    response.raise_for_status()

    response = requests.get(url + '/datasets')
    response.raise_for_status()
    dataset = response.json()[0]['dataset_id']

    response = requests.get(f'{url}/datasets/{dataset}/files')
    response.raise_for_status()
    assert len(response.json()) == 3

    response = requests.post(
        url + '/simulations', json={'dataset_id': dataset, 'dt': 0.001, 'steps': 2}
    )
    response.raise_for_status()
    result = response.json()['result_id']

    response = requests.get(f'{url}/results/{result}/download')
    response.raise_for_status()
    assert response.content.startswith(b'PK')
    assert requests.get(url + '/files/0/download').status_code == 404
