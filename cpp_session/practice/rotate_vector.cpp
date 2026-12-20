#include <algorithm>
#include <print>
#include <vector>

int main() {
    std::vector<int> data{10, 20, 30, 40, 50};

    // Rotate two elements to the end
    std::rotate(data.begin(), data.begin() + 2, data.end());

    for (auto value : data)
        std::println("{}", value);
}
