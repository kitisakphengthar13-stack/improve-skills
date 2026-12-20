#include <array>
#include <print>

template <typename dtype, std::size_t rows, std::size_t cols>
auto transpose(const std::array<std::array<dtype, cols>, rows>& matrix) {
    std::array<std::array<dtype, rows>, cols> result{};

    for (std::size_t i = 0; i < rows; i++) {
        for (std::size_t j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }

    return result;
}

int main() {
    std::array<std::array<int, 3>, 2> matrix{{
        {1, 2, 3},
        {4, 5, 6}
    }};

    for (const auto& row : transpose(matrix)) {
        for (auto value : row)
            std::print("{} ", value);

        std::println();
    }
}
