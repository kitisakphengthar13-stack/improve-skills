#include <map>
#include <print>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words{"apple", "orange", "apple", "banana", "orange"};
    std::map<std::string, int> frequency;

    for (const auto& word : words)
        frequency[word]++;

    for (const auto& [word, count] : frequency)
        std::println("{}: {}", word, count);
}
