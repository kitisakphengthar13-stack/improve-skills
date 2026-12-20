#include <array>
#include <print>
#include <span>

void scale(std::span<double> values, double factor) {
    for (auto& value : values)
        value *= factor;
}

int main() {
    std::array<double, 6> samples{1, 2, 3, 4, 5, 6};
    std::span<double> view(samples);

    scale(view.subspan(2, 3), 10);

    for (auto value : samples)
        std::println("{}", value);
}
