#pragma once
#include <vector>

namespace mo {
    using Matrix3D = std::vector<std::vector<std::vector<int>>>;

    class Calculator {
    private:
        int total;

    public:
        Calculator(int initial = 0);
        void add(int value);
        int get_total() const;

        // Declares a 3D matrix method (i x j x k) filled with an optional default value
        Matrix3D matrix(int i, int j, int k, int fill_value = 0) const;
    };

}
