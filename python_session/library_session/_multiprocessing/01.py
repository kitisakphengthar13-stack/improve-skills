from concurrent.futures import ThreadPoolExecutor
import time

total = 100_000_000
workers = 4
chunk = total // workers

start_time = time.perf_counter()

with ThreadPoolExecutor(max_workers=workers) as executor:
    # Divide the workload into non-overlapping ranges
    futures = [executor.submit(sum, (j * j for j in range(i * chunk,
               (i + 1) * chunk if i < workers - 1 else total)))
               for i in range(workers)]

    results = [future.result() for future in futures]

print("Result:", sum(results))
print(f"Time: {time.perf_counter() - start_time:,.2f}s")