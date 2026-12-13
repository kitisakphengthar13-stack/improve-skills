#pragma once

#include <vector>

namespace solver
{
    std::vector<float> cpu(
        const std::vector<float>& a,
        const std::vector<float>& b);

    std::vector<float> cuda(
        const std::vector<float>& a,
        const std::vector<float>& b);
}