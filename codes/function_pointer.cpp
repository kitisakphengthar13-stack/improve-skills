#include <print>
#include <tuple>

int square(int x) {
    return x * x;
}

int cube(int x) {
    return x * x * x;
}

using fp = int (*)(int);

std::tuple<fp, fp> myFunction() {
    return { square, cube };
}

int main() {
    auto [operation1, operation2] = myFunction();

    std::println("{} {}", operation1(5), operation2(5));
}