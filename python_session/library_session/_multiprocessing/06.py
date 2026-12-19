from concurrent.futures import ProcessPoolExecutor
import time

def compute(start, end):
    result = 0j

    for i in range(start, end):
        z = complex(i, 0.5)
        result += z * z

    return result

if __name__ == "__main__":
    total = 10_000_000
    processes = 4
    chunk = total // processes

    start_time = time.perf_counter()

    with ProcessPoolExecutor(max_workers=processes) as executor:
        # Each process computes a partial sum
        futures = [executor.submit(compute, i * chunk,
                                   (i + 1) * chunk if i < processes - 1 else total)
                   for i in range(processes)]

        # Combine partial results in the main process
        result = sum(future.result() for future in futures)

    print(f"Result: {result}")
    print(f"Time: {time.perf_counter() - start_time:,.2f}s")