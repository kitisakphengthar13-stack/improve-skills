#include <algorithm>
#include <print>
#include <vector>

int main() {
    std::vector<int> numbers{5, 2, 9, 4, 7, 8};

    auto middle = std::stable_partition(numbers.begin(), numbers.end(), [](int value) {
        return value % 2 == 0;
    });

    std::println("Even:");
    for (auto it = numbers.begin(); it != middle; ++it)
        std::println("{}", *it);

    std::println("Odd:");
    for (auto it = middle; it != numbers.end(); ++it)
        std::println("{}", *it);
}
