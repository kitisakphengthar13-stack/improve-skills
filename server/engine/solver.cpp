#include "solver.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

Solution solve(
    const std::vector<unsigned char>& mask, const std::vector<double>& initial,
    std::size_t rows, std::size_t cols, double alpha, double dx, double dy,
    double dt, std::size_t steps
) {
    if (!rows || !cols || rows > std::numeric_limits<std::size_t>::max() / cols
        || mask.size() != rows * cols || initial.size() != mask.size())
        throw std::invalid_argument("Inconsistent grid dimensions");

    if (!(std::isfinite(alpha) && std::isfinite(dx) && std::isfinite(dy)
        && std::isfinite(dt) && alpha > 0 && dx > 0 && dy > 0 && dt > 0))
        throw std::invalid_argument("Physical parameters must be finite and positive");

    // Explicit finite-difference coefficients and stability condition.
    const double rx = alpha * dt / (dx * dx), ry = alpha * dt / (dy * dy);
    if (!(rx + ry <= 0.5))
        throw std::invalid_argument("Explicit scheme unstable: rx + ry must be <= 0.5");

    if (std::any_of(initial.begin(), initial.end(), [](double t) { return !std::isfinite(t); }))
        throw std::invalid_argument("Initial temperatures must be finite");

    Solution out;
    out.temperature = initial;
    // Separate buffers preserve the previous time step during each update.
    auto next = initial;

    // Track temperature statistics over active material cells only.
    auto record = [&](double time) {
        double sum = 0, max = -std::numeric_limits<double>::infinity();
        std::size_t count = 0;
        for (std::size_t i = 0; i < mask.size(); ++i)
            if (mask[i]) {
                sum += out.temperature[i];
                max = std::max(max, out.temperature[i]);
                ++count;
            }
        if (!count)
            throw std::invalid_argument("Empty material mask");

        out.times.push_back(time);
        out.maximum.push_back(max);
        out.mean.push_back(sum / count);
    };

    // Advance the temperature field using the five-point stencil.
    record(0);
    for (std::size_t s = 0; s < steps; ++s) {
        for (std::size_t r = 0; r < rows; ++r)
            for (std::size_t c = 0; c < cols; ++c) {
                auto i = r * cols + c;
                if (!mask[i])
                    continue;

                const auto& t = out.temperature;
                double v = t[i];

                // Missing neighbours are insulated faces (zero heat flux).
                double l = c && mask[i - 1] ? t[i - 1] : v, h = c + 1 < cols && mask[i + 1] ? t[i + 1] : v;
                double u = r && mask[i - cols] ? t[i - cols] : v, d = r + 1 < rows && mask[i + cols] ? t[i + cols] : v;
                next[i] = v + rx * (l + h - 2 * v) + ry * (u + d - 2 * v);
            }
        out.temperature.swap(next);
        record((s + 1) * dt);
    }
    return out;
}
