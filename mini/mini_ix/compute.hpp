#pragma once

#include <vector>

namespace nvgpu {
    void launch(int* data, int size);
    std::vector<int> compute(int size);
}