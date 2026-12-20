#include <array>
#include <numeric>
#include <print>

int main() {
    std::array<double, 3> values{80, 90, 70};
    std::array<double, 3> weights{0.3, 0.5, 0.2};

    double total = std::inner_product(values.begin(), values.end(), weights.begin(), 0.0);
    double weight_sum = std::accumulate(weights.begin(), weights.end(), 0.0);

    std::println("Weighted average: {}", total / weight_sum);
}
