#include "compute.hpp"
#include <print>

int main() {
    auto result = nvgpu::compute(10);

    std::println("Result: {}", result);

    return 0;
}