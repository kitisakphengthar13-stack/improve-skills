#include <array>
#include <cstddef>
#include <cstdint>
#include <print>
#include <vector>

std::array<std::size_t, 256> histogram(const std::vector<std::uint8_t>& pixels) {
    std::array<std::size_t, 256> counts{};

    for (auto pixel : pixels)
        counts[pixel]++;

    return counts;
}

int main() {
    std::vector<std::uint8_t> pixels{0, 64, 64, 128, 180, 180, 180, 255};

    auto counts = histogram(pixels);

    for (std::size_t i = 0; i < counts.size(); i++) {
        if (counts[i] != 0)
            std::println("Intensity {}: {} pixels", i, counts[i]);
    }
}
