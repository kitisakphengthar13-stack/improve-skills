#include <cstddef>
#include <print>
#include <vector>

std::vector<double> convolve(const std::vector<double>& signal,
    const std::vector<double>& kernel) {
    if (signal.empty() || kernel.empty())
        return {};

    std::vector<double> result(signal.size() + kernel.size() - 1, 0);

    for (std::size_t i = 0; i < signal.size(); i++) {
        for (std::size_t j = 0; j < kernel.size(); j++)
            result[i + j] += signal[i] * kernel[j];
    }

    return result;
}

int main() {
    std::vector<double> signal{1, 2, 3, 4};
    std::vector<double> kernel{0.25, 0.5, 0.25};

    for (auto sample : convolve(signal, kernel))
        std::println("{:.2f}", sample);
}
