#include "compute.hpp"
#include <cuda_runtime.h>

namespace nvgpu {

    std::vector<int> compute(int size) {
        int* data;

        // Allocate unified memory
        cudaMallocManaged(&data, size * sizeof(int));

        // Execute GPU computation
        launch(data, size);
        cudaDeviceSynchronize();

        // Transfer results into a vector
        std::vector<int> result(data, data + size);

        cudaFree(data);

        return result;
    }
}