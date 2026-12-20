#include <algorithm>
#include <cstddef>
#include <print>
#include <string_view>
#include <unordered_map>

std::string_view longest_unique_substring(std::string_view text) {
    std::unordered_map<char, std::size_t> last_seen;
    std::size_t start = 0;
    std::size_t best_start = 0;
    std::size_t best_length = 0;

    for (std::size_t i = 0; i < text.size(); i++) {
        auto it = last_seen.find(text[i]);

        if (it != last_seen.end())
            start = std::max(start, it->second + 1);

        last_seen[text[i]] = i;

        if (i - start + 1 > best_length) {
            best_start = start;
            best_length = i - start + 1;
        }
    }

    return text.substr(best_start, best_length);
}

int main() {
    std::string_view text = "abcaefbb";

    std::println("Longest unique substring: {}", longest_unique_substring(text));
}
