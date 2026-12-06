#include "quardatic.hpp"
#include <cmath>
#include <stdexcept>
#include <print>
#include <format>
#include <ranges>

namespace qdt {
    // Quadratic calculation
    Roots quardatic(double a, double b, double c) {
        if (a == 0) {
            throw std::invalid_argument("a must not be zero");
        }

        double d = b * b - 4 * a * c;

        if (d == 0) {
            return { Complex(-b / (2 * a)) };
        }

        Complex delta = std::sqrt(Complex(d));

        return {
            (-b + delta) / (2 * a),
            (-b - delta) / (2 * a)
        };
    }

    // Overload display
    Roots quardatic(double a, double b, double c, bool display) {
        if (display) {
            std::println("Equation: {}x² {:+}x {:+} = 0", a, b, c);
        }

        return quardatic(a, b, c);
    }

    // Format real and complex roots
    std::string format(const Roots& roots) {
        auto values = roots | std::views::transform([](const Complex& x) {
            if (x.imag() == 0) {
                return std::format("{}", x.real());
            }

            return std::format("{}{:+}i", x.real(), x.imag());
            });

        return std::format("{:n:s}", values);
    }
}