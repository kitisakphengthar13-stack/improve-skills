#include <print>
#include <vector>

double series_resistance(const std::vector<double>& resistors) {
    double total = 0;

    for (auto resistor : resistors)
        total += resistor;

    return total;
}

double parallel_resistance(const std::vector<double>& resistors) {
    double conductance = 0;

    for (auto resistor : resistors)
        conductance += 1.0 / resistor;

    return 1.0 / conductance;
}

int main() {
    std::vector<double> resistors{100, 200, 300};

    std::println("Series: {:.2f} ohms", series_resistance(resistors));
    std::println("Parallel: {:.2f} ohms", parallel_resistance(resistors));
}
