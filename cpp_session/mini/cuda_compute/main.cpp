#include "compute.hpp"
#include <print>

int main() {
    auto result = nvgpu::compute(10'000);

    std::println("Result: {}", result);

    return 0;
}