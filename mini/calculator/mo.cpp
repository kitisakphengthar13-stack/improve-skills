#include "mo.hpp"

namespace mo {

    Calculator::Calculator(int initial) : total(initial) {}

    void Calculator::add(int value) {
        total += value;
    }

    int Calculator::get_total() const {
        return total;
    }

    Matrix3D Calculator::matrix(int i, int j, int k, int fill_value) const {
        // Creates an (i x j x k) 3D vector initialized with fill_value
        return Matrix3D(i, std::vector<std::vector<int>>\
            (j, std::vector<int>(k, fill_value)));
    }

}
