#include <print>

struct Circle {
    double radius;

    double area() const {
        return 3.141592653589793 * radius * radius;
    }
};

int main() {
    Circle circle{ 5.0 };

    std::println("Radius: {}", circle.radius);
    std::println("Area: {}", circle.area());

    circle.radius = 10.0;

    std::println("Radius: {}", circle.radius);
    std::println("Area: {}", circle.area());

    return 0;
}