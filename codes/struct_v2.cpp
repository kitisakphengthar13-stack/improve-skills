#include <print>
#include <cmath>

struct Point {
    double x{};
    double y{};
};

double distance(Point a, Point b) {
    return std::hypot(b.x - a.x, b.y - a.y);
}

int main() {
    Point a{ 0.0, 0.0 };
    Point b{ 3.0, 4.0 };

    double result = distance(a, b);

    std::println("Result: {}", result);

    return 0;
}