#include <numeric>
#include <print>

int main() {
    int a = 48;
    int b = 18;

    std::println("GCD: {}", std::gcd(a, b));
    std::println("LCM: {}", std::lcm(a, b));
}
