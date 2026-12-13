#include <iostream>

int add(int a, int b) {
    return a + b;
}

int divide(int a, int b) {
    return a / b;
}

using NewMaker = int (*)(int, int);

NewMaker new_add = add;
NewMaker new_divide = divide;

int main() {
    std::cout << new_add(10, 20) << '\n';
    std::cout << new_divide(20, 10) << '\n';
}