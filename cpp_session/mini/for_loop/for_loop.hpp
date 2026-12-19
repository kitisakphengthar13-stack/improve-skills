#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace for_loop {
    using size = std::size_t;
    using dtype = std::uint64_t;
    
    template <typename T>
    using vector = std::vector<T>;

    enum class Mode {
        Standard,
        Optimized
    };

    struct CudaResult {
        vector<dtype> data;
        double alloc_ms = 0.0;
        double kernel_ms = 0.0;
        double download_ms = 0.0;
        std::string device_name;
        int sm_count = 0;
    };

    inline constexpr size default_n = 1'000'000;

    vector<dtype> cpu(size n = default_n);
    CudaResult cuda(size n = default_n, Mode mode = Mode::Standard);
    CudaResult cuda(Mode mode);
}
