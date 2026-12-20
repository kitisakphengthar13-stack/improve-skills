#include <algorithm>
#include <iterator>
#include <print>
#include <vector>

int main() {
    std::vector<double> temperatures{23.5, 26.2, 28.0, 30.5, 24.8};
    std::vector<double> result;

    double minimum = 24.0;
    double maximum = 28.0;

    std::copy_if(temperatures.begin(), temperatures.end(), std::back_inserter(result),
        [minimum, maximum](double temperature) {
            return temperature >= minimum && temperature <= maximum;
        });

    for (auto temperature : result)
        std::println("{}", temperature);
}
