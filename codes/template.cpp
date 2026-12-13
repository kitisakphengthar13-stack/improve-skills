#include <print>
#include <string>
#include <vector>

template <typename Vec, typename Str>
std::string bot(const Vec& a, const Str& b) {
    std::string combined;
    for (int num : a) {
        combined += std::to_string(num) + " ";
    }
    return combined + b;
}

int main() {
    std::string word = "Ronaldo";
    std::vector<int> my_vector = {1, 2, 3, 4, 5};
    std::string result = bot(my_vector, word);

    std::println("{}", result);
    return 0;
}
