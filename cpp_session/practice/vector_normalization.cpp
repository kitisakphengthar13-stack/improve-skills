#include <array>
#include <cmath>
#include <numeric>
#include <print>

int main() {
    std::array<double, 3> data{3, 4, 0};

    double magnitude = std::sqrt(
        std::inner_product(data.begin(), data.end(), data.begin(), 0.0)
    );

    if (magnitude > 0) {
        for (auto& value : data)
            value /= magnitude;
    }

    for (auto value : data)
        std::println("{:.2f}", value);
}
