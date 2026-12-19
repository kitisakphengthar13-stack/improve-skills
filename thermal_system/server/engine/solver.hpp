#pragma once

#include <vector>
#include <cstddef>

// Final temperature field and per-step thermal statistics.
struct Solution {
    std::vector<double> temperature, times, maximum, mean;
};

// Solve transient 2D heat conduction on a masked, uniform grid.
Solution solve(
    const std::vector<unsigned char>& mask, const std::vector<double>& initial,
    std::size_t rows, std::size_t cols, double alpha, double dx, double dy,
    double dt, std::size_t steps
);
