#include <cmath>
#include <print>
#include <vector>

double rms(const std::vector<double>& samples) {
    double sum = 0;

    for (auto sample : samples)
        sum += sample * sample;

    return std::sqrt(sum / samples.size());
}

int main() {
    std::vector<double> samples{3, -3, 4, -4};

    std::println("RMS: {:.4f}", rms(samples));
}
