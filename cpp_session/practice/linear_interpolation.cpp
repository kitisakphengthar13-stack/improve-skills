#include <print>

double interpolate(double x, double x1, double y1, double x2, double y2) {
    return y1 + (x - x1) * (y2 - y1) / (x2 - x1);
}

int main() {
    // Estimate a value between two known points
    double x1 = 10, y1 = 20;
    double x2 = 20, y2 = 50;
    double x = 15;

    auto result = interpolate(x, x1, y1, x2, y2);

    std::println("Interpolated value: {}", result);
}
