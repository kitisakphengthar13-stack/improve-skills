#include "quardatic.hpp"
#include <print>

int main() {
    auto result = qdt::quardatic(1, -5, 6, true);

    std::println("Roots: {}", result);

    return 0;
}