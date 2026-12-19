#pragma once
#include <vector>
#include <cstddef>

namespace tensor {
    class Tensor {
    public:
        // Tensor dimensions (NCHW)
        std::size_t N;
        std::size_t C;
        std::size_t H;
        std::size_t W;

        // Contiguous host memory
        std::vector<float> data;

        Tensor(std::size_t n, std::size_t c,
            std::size_t h, std::size_t w);

        // Tensor size and index mapping
        std::size_t numel() const;

        std::size_t index(std::size_t n, std::size_t c,
            std::size_t h, std::size_t w) const;

        // Mutable and read-only element access
        float& operator()(std::size_t n, std::size_t c,
            std::size_t h, std::size_t w);

        const float& operator()(std::size_t n, std::size_t c,
            std::size_t h, std::size_t w) const;

        // CUDA operations
        void multiply(float value);
    };
}