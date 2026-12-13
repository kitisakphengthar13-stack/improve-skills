#include "circuit.hpp"
#include <stdexcept>

namespace circuit {

    float Circuit::total_resistance() const {
        switch (type) {
        case Connection::Resistor:
            return R;

            // Sum resistances in series
        case Connection::Series: {
            float result = 0.0f;

            for (const auto& child : children) {
                result += child.total_resistance();
            }

            return result;
        }

        // Sum reciprocal resistances in parallel
        case Connection::Parallel: {
            float result = 0.0f;

            for (const auto& child : children) {
                result += 1.0f / child.total_resistance();
            }

            return 1.0f / result;
        }
        }

        throw std::invalid_argument("Invalid connection");
    }

    // Calculate total current using Ohm's law
    float Circuit::total_current(float V) const {
        return V / total_resistance();
    }
}