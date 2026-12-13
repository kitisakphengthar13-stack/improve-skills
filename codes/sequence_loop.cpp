#include <print>
#include <string>

std::string sequence_condition(int n = 10) {
    std::string result;

    for (long long i = 0, j = 1, k = 1;
         i < n;
         ++i, j += 2, k += i + j) {
        if (!result.empty()) {
            result += ", ";
        }
        result += std::to_string(k);
    }

    return result;
}

int main() {
    std::println("Series (n=10): {}", sequence_condition());
    return 0;
}
