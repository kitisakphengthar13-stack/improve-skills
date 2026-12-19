import multiprocessing as mp
from multiprocessing import shared_memory
from concurrent.futures import ProcessPoolExecutor
import time


def worker(name, start, end):
    shm = shared_memory.SharedMemory(name=name)
    data = shm.buf.cast("q")

    try:
        # Each process writes to a separate region of shared memory
        for i in range(start, end):
            data[i] = i * i
    finally:
        data.release()
        shm.close()


if __name__ == "__main__":
    total = 100_000_000
    workers = 4
    itemsize = 8

    # Store results directly in shared memory without IPC serialization
    shm = shared_memory.SharedMemory(create=True, size=total * itemsize)

    try:
        ctx = mp.get_context("spawn")
        chunk = total // workers

        start_time = time.perf_counter()

        with ProcessPoolExecutor(max_workers=workers, mp_context=ctx) as executor:
            futures = [executor.submit(worker, shm.name, i * chunk,
                                       (i + 1) * chunk if i < workers - 1 else total)
                       for i in range(workers)]

            for future in futures:
                future.result()

        data = shm.buf.cast("q")

        try:
            print("First 10:", list(data[:10]))
            print("Last:", data[-1])
            print(f"Time: {time.perf_counter() - start_time:,.2f}s")
        finally:
            data.release()

    finally:
        shm.close()
        shm.unlink()