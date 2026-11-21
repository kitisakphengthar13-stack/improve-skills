
from pathlib import Path
import subprocess
from numba import cuda, complex64, int32

# Parallel Mandelbrot computation using complex numbers
def mandelbrot_kernel(c, out, max_iter):
    start = cuda.grid(1)
    stride = cuda.gridsize(1)
    for i in range(start, c.size, stride):
        z = c[i] - c[i]
        count = 0

        for j in range(max_iter):
            z = z * z + c[i]
            if z.real * z.real + z.imag * z.imag > 4.0:
                break
            count += 1

        out[i] = count

def build():
    output = Path(__file__).resolve().parent.parent / "compiled"
    output.mkdir(exist_ok=True)

    # Detect GPU compute capability
    cc = cuda.get_current_device().compute_capability
    arch = f"sm_{cc[0]}{cc[1]}"

    # Compile CUDA kernel to PTX
    ptx, _ = cuda.compile(
             mandelbrot_kernel,
             (complex64[:], int32[:], int32),
             device=False,
             abi="numba",
             cc=cc,
             opt=True,
             output="ptx",)

    path = output / "mandelbrot_cuda.ptx"
    path.write_text(ptx, encoding="utf-8")

    # Compile PTX to CUBIN
    subprocess.run(["ptxas", "-O3", f"-arch={arch}",
                   str(path), "-o", str(output / "mandelbrot_cuda.cubin")],
                   check=True,)

if __name__ == "__main__":
    build()
