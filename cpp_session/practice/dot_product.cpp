#include <array>
#include <numeric>
#include <print>

int main() {
    std::array<double, 3> a{1.5, 2.0, 3.0};
    std::array<double, 3> b{2.0, 4.0, 5.0};

    auto result = std::inner_product(a.begin(), a.end(), b.begin(), 0.0);

    std::println("Dot product: {}", result);
}
