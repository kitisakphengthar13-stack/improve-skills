#include <concepts>
#include <print>

template <typename dtype>
concept Numeric = std::integral<dtype> || std::floating_point<dtype>;

template <Numeric dtype>
dtype square(dtype value) {
    return value * value;
}

int main() {
    std::println("Integer: {}", square(12));
    std::println("Double: {:.2f}", square(2.5));
}
