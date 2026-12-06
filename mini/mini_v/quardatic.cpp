#include "quardatic.hpp"
#include <cmath>
#include <stdexcept>
#include <print>

namespace qdt {
    // Quardatic calculate
    std::vector<double> quardatic(double a, double b, double c) {
        if (a == 0) {
            throw std::invalid_argument("a must not be zero");
        }

        double d = b * b - 4 * a * c;

        if (d < 0) {
            throw std::domain_error("No real roots");
        }
        else if (d > 0) {
            double x1 = (-b + std::sqrt(d)) / (2 * a);
            double x2 = (-b - std::sqrt(d)) / (2 * a);

            return {x1, x2};
        }
        else {
            double x = -b / (2 * a);

            return {x};
        }
    }

    // Overload display
    std::vector<double> quardatic(double a, double b, double c, bool display) {
        if (display) {
            std::println("Equation: {}x² {:+}x {:+} = 0", a, b, c);
        }

        return quardatic(a, b, c);
    }
}