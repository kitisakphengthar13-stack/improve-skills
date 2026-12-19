from concurrent.futures import ProcessPoolExecutor
import time

def worker(start, end):
    for i in range(start, end):
        _ = i * i

if __name__ == "__main__":
    total = 100_000_000
    workers = 4
    chunk = total // workers

    start_time = time.perf_counter()

    with ProcessPoolExecutor(max_workers=workers) as executor:
        # Divide the workload into non-overlapping ranges
        futures = [executor.submit(worker, i * chunk,
                                   (i + 1) * chunk if i < workers - 1 else total)
                   for i in range(workers)]

        for future in futures:
            future.result()

    print(f"Time: {time.perf_counter() - start_time:,.2f}s")