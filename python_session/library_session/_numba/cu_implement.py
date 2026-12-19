import numpy as np
from numba import cuda


# Compile the function as a CUDA kernel for GPU execution.
@cuda.jit
def invert_image(src, dst):
    # Get the global thread coordinates in the 3D grid.
    x, y, z = cuda.grid(3)

    # Check whether the coordinates are within image boundaries.
    if x < src.shape[1] and y < src.shape[0] and z < src.shape[2]:
        # Invert the intensity of an individual color channel.
        dst[y, x, z] = 255 - src[y, x, z]


# Generate a random 5000 x 5000 image with three color channels.
image = np.random.randint(0, 256, (5_000, 5_000, 3), dtype=np.uint8)

# Transfer the input image from CPU to GPU memory.
src = cuda.to_device(image)

# Allocate GPU memory for the output image.
dst = cuda.device_array_like(src)

# Define the block dimensions (x, y, z).
# Each block contains 16 x 16 x 3 = 768 threads.
threads = (16, 16, 3)

# Calculate the grid dimensions using ceiling division.
blocks = ((image.shape[1] + threads[0] - 1) // threads[0],
          (image.shape[0] + threads[1] - 1) // threads[1],
          (image.shape[2] + threads[2] - 1) // threads[2])

# Launch the CUDA kernel.
invert_image[blocks, threads](src, dst)

# Copy the processed image back to CPU memory.
result = dst.copy_to_host()