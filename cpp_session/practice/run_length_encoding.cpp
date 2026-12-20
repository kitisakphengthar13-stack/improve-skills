#include <print>
#include <string>
#include <utility>
#include <vector>

auto encode(const std::string& input) {
    std::vector<std::pair<char, int>> result;

    for (char ch : input) {
        if (!result.empty() && result.back().first == ch)
            result.back().second++;
        else
            result.emplace_back(ch, 1);
    }

    return result;
}

int main() {
    std::string input = "AAAABBCCCCC";

    for (const auto& [ch, count] : encode(input))
        std::println("{}: {}", ch, count);
}
