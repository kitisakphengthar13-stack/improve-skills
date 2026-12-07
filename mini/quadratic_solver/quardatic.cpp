#include "quardatic.hpp"
#include <cmath>
#include <stdexcept>
#include <print>
#include <format>
#include <ranges>
#include <array>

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
        constexpr std::array subscripts{ "₁", "₂" };

        auto values = std::views::iota(std::size_t{ 0 }, roots.size())
            | std::views::transform([&](auto i) {
            const auto& x = roots[i];

            if (x.imag() == 0) {
                return std::format("x{} = {}",
                    subscripts.at(i), x.real());
            }

            return std::format("x{} = {}{:+}i",
                subscripts.at(i), x.real(), x.imag());
                });

        return std::format("{:n:s}", values);
    }
}