#include <array>
#include <print>

template <typename dtype, std::size_t size>
dtype trace(const std::array<std::array<dtype, size>, size>& matrix) {
    dtype result = 0;

    for (std::size_t i = 0; i < size; i++)
        result += matrix[i][i];

    return result;
}

int main() {
    std::array<std::array<int, 3>, 3> matrix{{
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    }};

    std::println("Trace: {}", trace(matrix));
}
