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

    # Benchmark 1: Sequential execution
    start_time = time.perf_counter()

    compute(0, total)

    sequential_time = time.perf_counter() - start_time

    # Benchmark 2: Multiprocessing
    start_time = time.perf_counter()

    with ProcessPoolExecutor(max_workers=processes) as executor:
        futures = [executor.submit(compute, i * chunk,
                                   (i + 1) * chunk if i < processes - 1 else total)
                   for i in range(processes)]

        for future in futures:
            future.result()

    process_time = time.perf_counter() - start_time

    # Benchmark 3: Multiprocessing + Threading
    start_time = time.perf_counter()

    with ProcessPoolExecutor(max_workers=processes) as executor:
        futures = [executor.submit(worker, i * chunk,
                                   (i + 1) * chunk if i < processes - 1 else total,
                                   threads)
                   for i in range(processes)]

        for future in futures:
            future.result()

    hybrid_time = time.perf_counter() - start_time

    # Display benchmark results
    print(f"Sequential:       {sequential_time:,.2f}s")
    print(f"Multiprocessing:  {process_time:,.2f}s")
    print(f"Process + Thread: {hybrid_time:,.2f}s")
    print()
    print(f"Process speedup:  {sequential_time / process_time:,.2f}x")
    print(f"Hybrid speedup:   {sequential_time / hybrid_time:,.2f}x")