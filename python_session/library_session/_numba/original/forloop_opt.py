from pathlib import Path
import os

# Enable maximum LLVM optimization
os.environ["NUMBA_OPT"] = "max"

from numba.pycc import CC

# Configure ahead-of-time (AOT) compilation
cc = CC("forloop_opt")

# Export the function with explicit argument and return types
@cc.export("sum_numbers", "int64(int32)")
def sum_numbers(n):
    total = 0
    for i in range(n):
        total += i

    return total

def build():
    output = Path(__file__).resolve().parent.parent / "compiled"
    output.mkdir(exist_ok=True)

    # Compile the optimized function into a native Python extension
    cc.output_dir = str(output)
    cc.compile()

if __name__ == "__main__":
    build()