#include <cstddef>
#include <print>
#include <type_traits>
#include <vector>

std::vector<int> slow_loop(int n) {
    std::vector<int> values;

    for (int i = 0; i < n; i++) {
        values.push_back(i);

        std::println("Latest result: {}", i);

        if (values.size() == n) {
            for (int& value : values) {
                value++;
                std::println("Updated result: {}", value);
            }
        }
    }

    return values;
}

template<typename A = std::vector<int>, typename B = std::size_t>
A fast_loop(int n) {
    std::vector<int> values;

    for (int i = 0; i < n; i++) {
        values.push_back(i + 1);
    }

    if constexpr (std::is_same_v<A, B>) {
        return static_cast<B>(values.size());
    }
    else {
        return values;
    }
}

int main() {
    int n = 100'000;

    std::vector<int> slow_result = slow_loop(n);
    std::vector<int> fast_result = fast_loop(n);
    std::size_t fast_count = fast_loop<std::size_t>(n);

    std::println("Slow loop result: {}", slow_result);
    std::println("Fast loop result: {}", fast_result);
    std::println("Fast loop count: {}", fast_count);

    return 0;
}
