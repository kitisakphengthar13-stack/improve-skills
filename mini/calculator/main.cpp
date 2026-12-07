#include <iostream>
#include <print>
#include "mo.hpp"

int main() {
    mo::Calculator calc(10);
    calc.add(5);
    std::cout << "Total: " << calc.get_total() << '\n';

    // Create a 2 x 2 x 2 matrix filled with 10s
    auto grid = calc.matrix(2, 2, 2, 10);

    std::println("Grid: {}", grid);

    // Update an element at layer 1, row 1, column 1
    grid[1][1][1] = 100;

    std::println("Grid: {}", grid);
    std::println("Grid[1][1][1]: {}", grid[1][1][1]);

    return 0;
}