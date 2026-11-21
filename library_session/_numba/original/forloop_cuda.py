from pathlib import Path
import subprocess
from numba import cuda, float32

# Parallel GPU computation using a grid-stride loop
def square_kernel(a, out):
    start = cuda.grid(1)
    stride = cuda.gridsize(1)
    for i in range(start, a.size, stride):
        out[i] = a[i] * a[i]

def build():
    output = Path(__file__).resolve().parent.parent / "compiled"
    output.mkdir(exist_ok=True)

    # Detect GPU compute capability
    cc = cuda.get_current_device().compute_capability
    arch = f"sm_{cc[0]}{cc[1]}"

    # Compile CUDA kernel to PTX
    ptx, _ = cuda.compile(
             square_kernel,
             (float32[:], float32[:]),
             device=False,
             abi="numba",
             cc=cc,
             opt=True,
             output="ptx",)

    path = output / "forloop_cuda.ptx"
    path.write_text(ptx, encoding="utf-8")

    # Compile PTX to CUBIN
    subprocess.run(["ptxas", "-O3", f"-arch={arch}",
                   str(path), "-o", str(output / "forloop_cuda.cubin")],
                   check=True,)

if __name__ == "__main__":
    build()