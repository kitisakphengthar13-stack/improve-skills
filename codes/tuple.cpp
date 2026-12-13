#include <tuple>
#include <string>
#include <iostream>

auto& ptr = std::cout;
using str = std::string;
using std::tuple;

tuple<int, float, str> show_tuple(int a, float b, str c) {
    return { a, b, c };
}

int main() {
    auto [a, b, c] = show_tuple(10, 3.14f, "Hello");

    ptr << a << " " << b << " " << c << '\n';
}