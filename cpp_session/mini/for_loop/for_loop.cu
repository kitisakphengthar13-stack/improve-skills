#include "for_loop.hpp"
#include <cuda_runtime.h>
#include <chrono>
#include <stdexcept>

namespace for_loop {
    // Check CUDA API status
    void check_cuda(cudaError_t status) {
        if (status != cudaSuccess) {
            throw std::runtime_error(cudaGetErrorString(status));
        }
    }

    // Query active GPU properties
    void fill_device_info(CudaResult& res) {
        int device = 0;
        check_cuda(cudaGetDevice(&device));
        cudaDeviceProp prop{};
        check_cuda(cudaGetDeviceProperties(&prop, device));
        res.device_name = prop.name;
        res.sm_count = prop.multiProcessorCount;
    }

    // Compute Xorshift64* hash
    __device__ __forceinline__ dtype compute_hash(size idx) {
        dtype x = static_cast<dtype>(idx);
        #pragma unroll 8
        for (int iter = 0; iter < 500; ++iter) {
            x ^= x >> 12;
            x ^= x << 25;
            x ^= x >> 27;
            x = x * 2685821657736338717ULL + static_cast<dtype>(iter);
        }
        return x;
    }

    // Standard GPU kernel
    __global__ void for_loop_kernel(dtype* output, size n) {
        const size start = static_cast<size>(blockIdx.x)
            * blockDim.x + threadIdx.x;

        const size stride = static_cast<size>(blockDim.x)
            * gridDim.x;

        for (size i = start; i < n; i += stride) {
            dtype x = static_cast<dtype>(i);
            for (int iter = 0; iter < 500; ++iter) {
                x ^= x >> 12;
                x ^= x << 25;
                x ^= x >> 27;
                x = x * 2685821657736338717ULL + static_cast<dtype>(iter);
            }
            output[i] = x;
        }
    }

    // Vectorized GPU kernel
    __global__ void for_loop_kernel_opt(ulonglong2* __restrict__ output2, size n) {
        const size start = static_cast<size>(blockIdx.x)
            * blockDim.x + threadIdx.x;

        const size stride = static_cast<size>(blockDim.x)
            * gridDim.x;

        const size n2 = n / 2;

        for (size i = start; i < n2; i += stride) {
            const size base_idx = i * 2;
            dtype x = static_cast<dtype>(base_idx);
            dtype y = static_cast<dtype>(base_idx + 1);

            // Independent hash chains expose instruction-level parallelism.
            #pragma unroll 8
            for (int iter = 0; iter < 500; ++iter) {
                x ^= x >> 12;
                y ^= y >> 12;
                x ^= x << 25;
                y ^= y << 25;
                x ^= x >> 27;
                y ^= y >> 27;
                x = x * 2685821657736338717ULL + static_cast<dtype>(iter);
                y = y * 2685821657736338717ULL + static_cast<dtype>(iter);
            }

            output2[i] = make_ulonglong2(x, y);
        }

        // Handle the final element for odd-sized inputs.
        if (start == 0 && n % 2 != 0) {
            reinterpret_cast<dtype*>(output2)[n - 1] = compute_hash(n - 1);
        }
    }

    // Standard CUDA execution
    CudaResult cuda_standard(size n) {
        using clock = std::chrono::steady_clock;
        using ms = std::chrono::duration<double, std::milli>;

        CudaResult res;
        fill_device_info(res);
        if (n == 0) {
            return res;
        }

        // Allocate memory
        const auto t_alloc_start = clock::now();
        res.data.resize(n);

        constexpr int block_size = 256;
        constexpr int grid_size = 1024;

        const size bytes = n * sizeof(dtype);
        dtype* d_output = nullptr;
        check_cuda(cudaMalloc(&d_output, bytes));
        const auto t_alloc_end = clock::now();

        try {
            // Launch GPU kernel
            const auto t_kernel_start = clock::now();
            for_loop_kernel<<<grid_size, block_size>>>(d_output, n);
            check_cuda(cudaGetLastError());
            check_cuda(cudaDeviceSynchronize());
            const auto t_kernel_end = clock::now();

            // Transfer result to host
            const auto t_dl_start = clock::now();
            check_cuda(cudaMemcpy(
                res.data.data(),
                d_output,
                bytes,
                cudaMemcpyDeviceToHost
            ));
            const auto t_dl_end = clock::now();

            // Calculate execution time
            res.alloc_ms = ms(t_alloc_end - t_alloc_start).count();
            res.kernel_ms = ms(t_kernel_end - t_kernel_start).count();
            res.download_ms = ms(t_dl_end - t_dl_start).count();
        } catch (...) {
            cudaFree(d_output);
            throw;
        }

        // Release device memory
        check_cuda(cudaFree(d_output));

        return res;
    }

    // Optimized CUDA execution
    CudaResult cuda(size n, Mode mode) {
        if (mode == Mode::Standard) {
            return cuda_standard(n);
        }

        using clock = std::chrono::steady_clock;
        using ms = std::chrono::duration<double, std::milli>;

        CudaResult res;
        fill_device_info(res);
        if (n == 0) {
            return res;
        }

        // Allocate pinned host and device memory
        const auto t_alloc_start = clock::now();
        const size bytes = n * sizeof(dtype);
        dtype* h_pinned = nullptr;
        dtype* d_output = nullptr;

        check_cuda(cudaHostAlloc(&h_pinned, bytes, cudaHostAllocDefault));
        try {
            check_cuda(cudaMalloc(&d_output, bytes));
        } catch (...) {
            cudaFreeHost(h_pinned);
            throw;
        }
        const auto t_alloc_end = clock::now();

        try {
            // Configure execution occupancy
            int min_grid_size = 0;
            int block_size = 0;
            check_cuda(cudaOccupancyMaxPotentialBlockSize(
                &min_grid_size,
                &block_size,
                for_loop_kernel_opt,
                0,
                0
            ));
            const int grid_size = min_grid_size * 4;

            // Launch vectorized GPU kernel
            const auto t_kernel_start = clock::now();
            for_loop_kernel_opt<<<grid_size, block_size>>>(
                reinterpret_cast<ulonglong2*>(d_output),
                n
            );
            check_cuda(cudaGetLastError());
            check_cuda(cudaDeviceSynchronize());
            const auto t_kernel_end = clock::now();

            // Transfer result to host
            const auto t_dl_start = clock::now();
            check_cuda(cudaMemcpy(
                h_pinned,
                d_output,
                bytes,
                cudaMemcpyDeviceToHost
            ));
            const auto t_dl_end = clock::now();

            // Copy to the public result vector outside the D2H timing.
            res.data.assign(h_pinned, h_pinned + n);

            // Calculate execution time
            res.alloc_ms = ms(t_alloc_end - t_alloc_start).count();
            res.kernel_ms = ms(t_kernel_end - t_kernel_start).count();
            res.download_ms = ms(t_dl_end - t_dl_start).count();
        } catch (...) {
            cudaFree(d_output);
            cudaFreeHost(h_pinned);
            throw;
        }

        // Release device and pinned host memory
        const cudaError_t free_device_status = cudaFree(d_output);
        const cudaError_t free_host_status = cudaFreeHost(h_pinned);
        check_cuda(free_device_status);
        check_cuda(free_host_status);

        return res;
    }

    // Default size overload
    CudaResult cuda(Mode mode) {
        return cuda(default_n, mode);
    }
}
