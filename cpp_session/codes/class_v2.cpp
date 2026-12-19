#include <print>
#include <cmath>

class Point {
private:
    double x_, y_, z_, w_;

public:
    Point(double x, double y, double z, double w)
        : x_{ x }, y_{ y }, z_{ z }, w_{ w } {
    }

    double distanceTo(const Point& other) const {
        return std::hypot(
            std::hypot(
                other.x_ - x_,
                other.y_ - y_,
                other.z_ - z_
            ),
            other.w_ - w_
        );
    }
};

int main() {
    Point a{ 3.0, -3.0, 4.0, 2.0 };
    Point b{ 3.0, 4.0, 8.0, 5.0 };
    Point c{ 1.0, -7.0, -3.0, 6.0 };
    Point d{ 2.0, 5.0, -1.0, 4.0 };

    std::println("Distance AB: {:.2f}", a.distanceTo(b));
    std::println("Distance AC: {:.2f}", a.distanceTo(c));
    std::println("Distance AD: {:.2f}", a.distanceTo(d));
    std::println("Distance BC: {:.2f}", b.distanceTo(c));
    std::println("Distance BD: {:.2f}", b.distanceTo(d));
    std::println("Distance CD: {:.2f}", c.distanceTo(d));

    return 0;
}