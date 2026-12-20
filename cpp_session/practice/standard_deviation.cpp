#include <cmath>
#include <numeric>
#include <print>
#include <vector>

int main() {
    std::vector<double> data{2, 4, 4, 4, 5, 5, 7, 9};

    double mean = std::accumulate(data.begin(), data.end(), 0.0) / data.size();
    double sum = 0;

    for (auto value : data)
        sum += (value - mean) * (value - mean);

    double deviation = std::sqrt(sum / data.size());

    std::println("Mean: {}", mean);
    std::println("Population standard deviation: {}", deviation);
}
