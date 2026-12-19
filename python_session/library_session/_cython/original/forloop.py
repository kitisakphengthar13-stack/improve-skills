from pathlib import Path
import subprocess
import cython

# Define a C-callable function with explicit C data types
@cython.ccall
@cython.locals(i=cython.int, total=cython.longlong)
def sum_numbers(n: cython.int) -> cython.longlong:
    total = 0

    for i in range(n):
        total += i

    return total

def build():
    path = Path(__file__).resolve()
    output = path.parent.parent / "compiled"
    output.mkdir(exist_ok=True)

    # Compile the Python module into a native extension (.pyd)
    subprocess.run(["cythonize", "-b", str(path)],
                   cwd=output,
                   check=True,)

if __name__ == "__main__":
    build()