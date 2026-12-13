#pragma once
#include <vector>

namespace circuit {

    // Circuit connection types
    enum class Connection {
        Resistor,
        Series,
        Parallel
    };

    class Circuit {
    public:
        Connection type;
        float R = 0.0f; // Individual resistance (ohms)

        // Nested circuit components
        std::vector<Circuit> children;

        // Calculate equivalent resistance
        float total_resistance() const;

        // Calculate total current from applied voltage
        float total_current(float V) const;
    };
}