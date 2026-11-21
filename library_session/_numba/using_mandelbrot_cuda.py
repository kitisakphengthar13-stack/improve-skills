import cupy as cp
from compiled.mandelbrot_cuda_wrapper import mandelbrot

c = cp.array([0+0j, 1+1j, -1+0j, 2+2j], dtype=cp.complex64)

result = mandelbrot(c, max_iter=1000)
print(result.get())