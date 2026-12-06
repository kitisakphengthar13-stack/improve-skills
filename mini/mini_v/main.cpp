#include "quardatic.hpp"
#include <print>

int main() {
    auto result = qdt::quardatic(2, -8, 10, true);

    std::println("Roots: [{}]", qdt::format(result));

    return 0;
}