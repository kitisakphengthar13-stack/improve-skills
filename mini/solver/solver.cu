#include "solver.hpp"
#include <cuda_runtime.h>
#include <stdexcept>

namespace solver
{
    namespace
    {
        void check_cuda(cudaError_t status)
        {
            if (status != cudaSuccess)
            {
                throw std::runtime_error(
                    cudaGetErrorString(status));
            }
        }

        __global__ void add_kernel(
            const float* a,
            const float* b,
            float* c,
            std::size_t n)
        {
            std::size_t i =
                static_cast<std::size_t>(blockIdx.x)
                * blockDim.x + threadIdx.x;

            if (i < n)
            {
                c[i] = a[i] + b[i];
            }
        }
    }

    std::vector<float> cuda(
        const std::vector<float>& a,
        const std::vector<float>& b)
    {
        if (a.size() != b.size())
        {
            throw std::invalid_argument("Input size mismatch");
        }

        std::size_t n = a.size();
        std::size_t bytes = n * sizeof(float);

        std::vector<float> c(n);

        if (n == 0)
        {
            return c;
        }

        float* d_a = nullptr;
        float* d_b = nullptr;
        float* d_c = nullptr;

        try
        {
            // Allocate device memory
            check_cuda(cudaMalloc(&d_a, bytes));
            check_cuda(cudaMalloc(&d_b, bytes));
            check_cuda(cudaMalloc(&d_c, bytes));

            // Transfer input to device
            check_cuda(cudaMemcpy(
                d_a, a.data(), bytes,
                cudaMemcpyHostToDevice));

            check_cuda(cudaMemcpy(
                d_b, b.data(), bytes,
                cudaMemcpyHostToDevice));

            // Execution configuration
            constexpr unsigned int block_size = 256;

            unsigned int grid_size =
                (n + block_size - 1) / block_size;

            // Launch kernel
            add_kernel<<<grid_size, block_size>>>(
                d_a, d_b, d_c, n);

            check_cuda(cudaGetLastError());

            // Transfer result to host
            check_cuda(cudaMemcpy(
                c.data(), d_c, bytes,
                cudaMemcpyDeviceToHost));
        }
        catch (...)
        {
            cudaFree(d_a);
            cudaFree(d_b);
            cudaFree(d_c);
            throw;
        }

        // Release device memory
        cudaFree(d_a);
        cudaFree(d_b);
        cudaFree(d_c);

        return c;
    }
}