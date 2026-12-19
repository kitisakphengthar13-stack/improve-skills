#include <iostream>

class Counter {
private:
    int private_value = 0;

public:
    int public_value = 0;

    int private_count() {
        return ++private_value;
    }

    int public_count() {
        return ++public_value;
    }
};

int main() {
    Counter a;
    a.public_value = 10;

    Counter b;

    std::cout << a.private_count() << '\n';
    std::cout << a.public_count() << '\n';
    std::cout << b.private_count() << '\n';
    std::cout << b.public_count() << '\n';
}