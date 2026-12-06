#include <iostream>
#include "mo.hpp"

int main() {
    mo::Calculator calc(10);
    calc.add(5);
    std::cout << "Total: " << calc.get_total() << '\n';

    // Create a 2 x 3 x 4 3D matrix filled with 0s
    auto grid = calc.matrix(2, 3, 4);

    // Modify an element at [layer 1][row 2][col 3]
    grid[1][2][3] = 99;

    std::cout << "Grid[1][2][3]: " << grid[1][2][3] << '\n';
    std::cout << "Grid[0][0][0]: " << grid[0][0][0] << '\n';

    return 0;
}
