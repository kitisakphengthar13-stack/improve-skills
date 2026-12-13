#include <print>
#include "circuit.hpp"

using circuit::Circuit;
using circuit::Connection;

int main() {
    // Individual resistors (ohms)
    Circuit r1{ Connection::Resistor, 10 };
    Circuit r2{ Connection::Resistor, 20 };
    Circuit r3{ Connection::Resistor, 30 };

    // Connect R2 and R3 in parallel
    Circuit parallel{ Connection::Parallel };
    parallel.children = { r2, r3 };

    // Connect R1 in series with the parallel branch
    Circuit series{ Connection::Series };
    series.children = { r1, parallel };

    // Calculate equivalent resistance and total current at 110 V
    std::println("Resistance: {} Ω", series.total_resistance());
    std::println("Current: {} A", series.total_current(110));
}