#include <iostream>

class Multiply {
public:
    int factor;

    Multiply(int value) : factor(value) {}

    int calculate(int x) const {
        return x * factor;
    }
};

int main() {
    Multiply double_value(2);
    Multiply triple_value(3);

    std::cout << double_value.calculate(10) << '\n';
    std::cout << triple_value.calculate(10) << '\n';
}