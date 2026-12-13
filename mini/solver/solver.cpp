#include "solver.hpp"
#include <stdexcept>

namespace solver
{
    std::vector<float> cpu(
        const std::vector<float>& a,
        const std::vector<float>& b)
    {
        if (a.size() != b.size())
        {
            throw std::invalid_argument("Input size mismatch");
        }

        std::vector<float> c(a.size());

        for (std::size_t i = 0; i < a.size(); ++i)
        {
            c[i] = a[i] + b[i];
        }

        return c;
    }
}