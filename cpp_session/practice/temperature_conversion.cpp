#include <algorithm>
#include <print>
#include <vector>

int main() {
    std::vector<double> celsius{0, 20, 37, 100};
    std::vector<double> fahrenheit(celsius.size());

    std::transform(celsius.begin(), celsius.end(), fahrenheit.begin(), [](double value) {
        return value * 9.0 / 5.0 + 32.0;
    });

    for (std::size_t i = 0; i < celsius.size(); i++)
        std::println("{} C = {:.1f} F", celsius[i], fahrenheit[i]);
}
