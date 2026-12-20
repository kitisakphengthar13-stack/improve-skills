#include <algorithm>
#include <print>
#include <vector>

int main() {
    std::vector<int> numbers{4, 8, 15, 16, 23, 42};
    int target = 23;

    auto it = std::lower_bound(numbers.begin(), numbers.end(), target);

    if (it != numbers.end() && *it == target)
        std::println("Index: {}", it - numbers.begin());
    else
        std::println("Not found");
}
