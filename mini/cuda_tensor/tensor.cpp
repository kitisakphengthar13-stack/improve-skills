#include "tensor.hpp"

namespace tensor {

    // Initialize shape and allocate host memory
    Tensor::Tensor(std::size_t n, std::size_t c,
        std::size_t h, std::size_t w)
        : N(n), C(c), H(h), W(w), data(n* c* h* w) {
    }

    std::size_t Tensor::numel() const {
        return data.size();
    }

    // Convert NCHW coordinates to a linear memory offset
    std::size_t Tensor::index(std::size_t n, std::size_t c,
        std::size_t h, std::size_t w) const {
        return ((n * C + c) * H + h) * W + w;
    }

    // Mutable element access
    float& Tensor::operator()(std::size_t n, std::size_t c,
        std::size_t h, std::size_t w) {
        return data[index(n, c, h, w)];
    }

    // Read-only element access
    const float& Tensor::operator()(std::size_t n, std::size_t c,
        std::size_t h, std::size_t w) const {
        return data[index(n, c, h, w)];
    }
}