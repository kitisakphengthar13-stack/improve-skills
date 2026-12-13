#include "solver.hpp"
#include <iostream>

int main()
{
    std::vector<float> a{1, 2, 3, 4, 5};
    std::vector<float> b{6, 7, 8, 9, 10};

    auto cpu_result = solver::cpu(a, b);
    auto gpu_result = solver::cuda(a, b);

    for (float value : gpu_result)
    {
        std::cout << value << '\n';
    }
}