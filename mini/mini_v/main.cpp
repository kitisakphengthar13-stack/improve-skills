#include "quardatic.hpp"
#include <print>

int main() {
    auto result = qdt::quardatic(5, -7, 2, true);

    std::println("Roots: {}", qdt::format(result));

    return 0;
}