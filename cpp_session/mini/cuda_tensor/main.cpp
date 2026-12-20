#include <print>
#include "tensor.hpp"

using tensor::Tensor;

int main() {
    Tensor t(1'000, 3, 255, 255);

    // Initialize tensor elements
    for (std::size_t i = 0; i < t.numel(); ++i) {
        t.data[i] = static_cast<float>(i);
    }

    std::println("Shape: [{}, {}, {}, {}]", t.N, t.C, t.H, t.W);
    std::println("Elements: {}", t.numel());
    // std::println("Input: {}", t.data);

    // Execute scalar multiplication on GPU
    t.multiply(2.0f);

    // std::println("Output: {}", t.data);

    return 0;
}