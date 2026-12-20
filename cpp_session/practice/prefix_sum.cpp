#include <numeric>
#include <print>
#include <vector>

int main() {
    std::vector<int> data{10, 20, 30, 40, 50};
    std::vector<int> result(data.size());

    std::partial_sum(data.begin(), data.end(), result.begin());

    for (auto value : result)
        std::println("{}", value);
}
