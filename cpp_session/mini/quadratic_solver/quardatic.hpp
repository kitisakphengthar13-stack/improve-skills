#pragma once

#include <vector>
#include <complex>
#include <string>

namespace qdt {
    using Complex = std::complex<double>;
    using Roots = std::vector<Complex>;

    Roots quardatic(double a, double b, double c);
    Roots quardatic(double a, double b, double c, bool display);

    std::string format(const Roots& roots);
}