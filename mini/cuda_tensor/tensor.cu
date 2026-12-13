#include "tensor.hpp"
#include <cuda_runtime.h>
#include <thrust/device_vector.h>
#include <thrust/copy.h>
#include <stdexcept>

namespace tensor {

    // Element-wise scalar multiplication
    __global__ void multiply_kernel(float* data,
        float value, std::size_t size) {

        std::size_t i =
            static_cast<std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;

        if (i < size) {
            data[i] *= value;
        }
    }

    void Tensor::multiply(float value) {
        if (data.empty()) {
            return;
        }

        // Allocate device memory and transfer host data
        thrust::device_vector<float> device_data(data.begin(), data.end());

        // Configure and launch CUDA kernel
        constexpr int threads = 256;
        std::size_t blocks = (numel() + threads - 1) / threads;

        multiply_kernel << <blocks, threads >> > (
            thrust::raw_pointer_cast(device_data.data()),
            value,
            numel()
            );

        cudaError_t error = cudaGetLastError();

        if (error != cudaSuccess) {
            throw std::runtime_error(cudaGetErrorString(error));
        }

        // Transfer computed results back to host memory
        thrust::copy(
            device_data.begin(),
            device_data.end(),
            data.begin()
        );
    }
}