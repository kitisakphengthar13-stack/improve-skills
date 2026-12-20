#include <print>

double output_voltage(double input, double r1, double r2) {
    return input * r2 / (r1 + r2);
}

int main() {
    double input = 12.0;
    double r1 = 1000.0;
    double r2 = 2000.0;

    std::println("Output voltage: {} V", output_voltage(input, r1, r2));
}
