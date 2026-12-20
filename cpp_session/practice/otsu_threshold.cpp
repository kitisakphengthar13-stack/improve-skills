#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <print>
#include <span>

std::optional<std::uint8_t> otsu_threshold(std::span<const std::uint8_t> pixels) {
    std::array<std::size_t, 256> histogram{};
    double sum = 0;

    for (auto pixel : pixels) {
        histogram[pixel]++;
        sum += pixel;
    }

    std::size_t background = 0;
    double background_sum = 0;
    double best_variance = -1;
    std::uint8_t threshold = 0;

    for (std::size_t i = 0; i < histogram.size() - 1; i++) {
        background += histogram[i];
        background_sum += static_cast<double>(i) * histogram[i];

        auto foreground = pixels.size() - background;

        if (background == 0 || foreground == 0)
            continue;

        double difference = background_sum / background - (sum - background_sum) / foreground;
        double variance = static_cast<double>(background) * foreground * difference * difference;

        if (variance > best_variance) {
            best_variance = variance;
            threshold = static_cast<std::uint8_t>(i);
        }
    }

    if (best_variance < 0)
        return std::nullopt;

    return threshold;
}

int main() {
    std::array<std::uint8_t, 8> pixels{15, 18, 20, 25, 180, 190, 200, 220};

    if (auto threshold = otsu_threshold(pixels)) {
        std::println("Otsu threshold: {}", static_cast<int>(*threshold));

        for (auto pixel : pixels)
            std::print("{} ", pixel > *threshold ? 255 : 0);

        std::println();
    }
    else {
        std::println("No valid intensity split");
    }
}
