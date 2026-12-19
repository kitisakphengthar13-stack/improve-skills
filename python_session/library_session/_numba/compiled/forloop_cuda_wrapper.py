from pathlib import Path
from dotenv import dotenv_values
import numpy as np
import cupy as cp

# Load the precompiled CUDA kernel from CUBIN
path = Path(__file__).resolve().parent
name = dotenv_values(path / "secret" / "forloop_cuda.env")["KERNEL_SYMBOL"]
kernel = cp.RawModule(path=str(path / "forloop_cuda.cubin")).get_function(name)

def square(a):
    # Transfer input to GPU and allocate output memory
    a = cp.asarray(a, dtype=cp.float32)
    out = cp.empty_like(a)

    # Prepare array arguments for the Numba CUDA ABI
    def args(arr):
        return (np.uint64(0), np.uint64(0),
                np.int64(arr.size), np.int64(arr.itemsize),
                arr, np.int64(arr.size), np.int64(arr.strides[0]))

    # Configure and launch parallel GPU threads
    threads = 256
    blocks = (a.size + threads - 1) // threads
    kernel((blocks,), (threads,), args(a) + args(out))

    return out