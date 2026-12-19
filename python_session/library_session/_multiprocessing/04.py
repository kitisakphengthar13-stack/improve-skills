from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
import time

def compute(start, end):
    for i in range(start, end):
        _ = i * i

def worker(start, end, threads):
    # Divide each process's workload among its threads
    chunk = (end - start) // threads

    with ThreadPoolExecutor(max_workers=threads) as executor:
        futures = [executor.submit(compute, start + i * chunk,
                                   start + (i + 1) * chunk if i < threads - 1 else end)
                   for i in range(threads)]

        for future in futures:
            future.result()

if __name__ == "__main__":
    total = 100_000_000
    processes = 4
    threads = 2
    chunk = total // processes

    start_time = time.perf_counter()

    with ProcessPoolExecutor(max_workers=processes) as executor:
        # Assign independent ranges to each process
        futures = [executor.submit(worker, i * chunk,
                                   (i + 1) * chunk if i < processes - 1 else total,
                                   threads)
                   for i in range(processes)]

        for future in futures:
            future.result()

    print(f"Time: {time.perf_counter() - start_time:,.2f}s")