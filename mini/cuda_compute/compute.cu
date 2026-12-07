#include "compute.hpp"
#include <cuda_runtime.h>
#include <device_launch_parameters.h>

namespace nvgpu {

    __global__ void kernel(int* data, int size) {
        int i = blockIdx.x * blockDim.x + threadIdx.x;

        if (i < size) {
            data[i] = i * i;
        }
    }

    void launch(int* data, int size) {
        constexpr int threads = 256;
        int blocks = (size + threads - 1) / threads;

        kernel<<<blocks, threads>>>(data, size);
    }
}