#include <algorithm>
#include <print>
#include <string>

bool is_palindrome(const std::string& text) {
    return std::equal(text.begin(), text.begin() + text.size() / 2, text.rbegin());
}

int main() {
    std::println("level: {}", is_palindrome("level"));
    std::println("hello: {}", is_palindrome("hello"));
}
