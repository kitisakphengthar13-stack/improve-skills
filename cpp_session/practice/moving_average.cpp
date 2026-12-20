#include <print>
#include <vector>

std::vector<double> moving_average(const std::vector<double>& data, std::size_t window) {
    std::vector<double> result;
    if (window == 0 || window > data.size())
        return result;

    double sum = 0;
    for (std::size_t i = 0; i < data.size(); i++) {
        sum += data[i];

        if (i >= window)
            sum -= data[i - window];

        if (i + 1 >= window)
            result.push_back(sum / window);
    }

    return result;
}

int main() {
    std::vector<double> data{10, 20, 30, 40, 50};

    for (auto value : moving_average(data, 3))
        std::println("{}", value);
}
