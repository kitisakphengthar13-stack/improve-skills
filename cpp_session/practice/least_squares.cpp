#include <array>
#include <cstddef>
#include <optional>
#include <print>

struct Line {
    double slope;
    double intercept;
};

template <std::size_t count>
std::optional<Line> fit_line(const std::array<double, count>& x,
    const std::array<double, count>& y) {
    static_assert(count >= 2);

    double mean_x = 0;
    double mean_y = 0;

    for (std::size_t i = 0; i < count; i++) {
        mean_x += x[i];
        mean_y += y[i];
    }

    mean_x /= count;
    mean_y /= count;

    double covariance = 0;
    double variance = 0;

    for (std::size_t i = 0; i < count; i++) {
        covariance += (x[i] - mean_x) * (y[i] - mean_y);
        variance += (x[i] - mean_x) * (x[i] - mean_x);
    }

    if (variance == 0)
        return std::nullopt;

    double slope = covariance / variance;

    return Line{slope, mean_y - slope * mean_x};
}

int main() {
    std::array x{1.0, 2.0, 3.0, 4.0, 5.0};
    std::array y{2.1, 4.0, 5.9, 8.2, 10.1};

    if (auto line = fit_line(x, y))
        std::println("y = {:.3f}x {:+.3f}", line->slope, line->intercept);
    else
        std::println("Cannot fit a unique line");
}
