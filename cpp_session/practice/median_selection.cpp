#include <algorithm>
#include <cstddef>
#include <optional>
#include <print>
#include <vector>

std::optional<double> median(std::vector<double> values) {
    if (values.empty())
        return std::nullopt;

    std::size_t middle = values.size() / 2;
    auto it = values.begin() + middle;

    std::nth_element(values.begin(), it, values.end());

    if (values.size() % 2 != 0)
        return *it;

    auto lower = std::max_element(values.begin(), it);
    return (*lower / 2.0) + (*it / 2.0);
}

int main() {
    std::vector<double> values{7, 2, 9, 4, 1, 6};

    if (auto result = median(values))
        std::println("Median: {}", *result);
}
