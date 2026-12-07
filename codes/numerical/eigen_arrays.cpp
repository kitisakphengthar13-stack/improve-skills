#include <iostream>
#include <vector>
#include <list>
#include <array>
#include <eigen3/Eigen/Dense>

int main() {
    std::vector<float> a = { 1, 2, 3 };
    std::list<float> b = { 1, 2, 3 };
    std::array<float, 3> c = { 1, 2, 3 };

    Eigen::ArrayXd d(3);
    d << 1.5, 2.5, 3.5;

    d = d.square() - 7;

    std::cout << d << "\n";
}