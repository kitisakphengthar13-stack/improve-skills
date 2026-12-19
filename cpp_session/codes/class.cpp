#include <print>

class Circle {
private:
    double radius_;

public:
    explicit Circle(double radius): radius_{ radius } {}

    double getRadius() const {
        return radius_;
    }

    void setRadius(double radius) {
        radius_ = radius;
    }

    double area() const {
        return 3.141592653589793 * radius_ * radius_;
    }
};

int main() {
    Circle circle{ 5.0 };

    std::println("Radius: {}", circle.getRadius());
    std::println("Area: {}", circle.area());

    circle.setRadius(10.0);

    std::println("Radius: {}", circle.getRadius());
    std::println("Area: {}", circle.area());

    return 0;
}