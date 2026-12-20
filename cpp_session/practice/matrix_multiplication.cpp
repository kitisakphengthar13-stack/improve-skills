#include <array>
#include <cstddef>
#include <print>

template <typename dtype, std::size_t rows, std::size_t shared, std::size_t cols>
auto multiply(const std::array<std::array<dtype, shared>, rows>& a,
    const std::array<std::array<dtype, cols>, shared>& b) {
    std::array<std::array<dtype, cols>, rows> result{};

    for (std::size_t i = 0; i < rows; i++) {
        for (std::size_t j = 0; j < cols; j++) {
            for (std::size_t k = 0; k < shared; k++)
                result[i][j] += a[i][k] * b[k][j];
        }
    }

    return result;
}

int main() {
    std::array<std::array<int, 3>, 2> a{{{1, 2, 3}, {4, 5, 6}}};
    std::array<std::array<int, 2>, 3> b{{{7, 8}, {9, 10}, {11, 12}}};

    for (const auto& row : multiply(a, b)) {
        for (auto value : row)
            std::print("{} ", value);

        std::println();
    }
}
