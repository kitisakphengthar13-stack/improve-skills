import cupy as cp
from compiled.forloop_cuda_wrapper import square

a = cp.arange(10_000_000, dtype=cp.float32)

result = square(a)
print(result.get())