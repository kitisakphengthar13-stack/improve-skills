#include <array>
#include <cstddef>
#include <print>

struct ConfusionMatrix {
    std::size_t tp = 0;
    std::size_t tn = 0;
    std::size_t fp = 0;
    std::size_t fn = 0;
};

template <std::size_t count>
ConfusionMatrix evaluate(const std::array<bool, count>& actual,
    const std::array<bool, count>& predicted) {
    ConfusionMatrix result;

    for (std::size_t i = 0; i < count; i++) {
        if (actual[i] && predicted[i])
            result.tp++;
        else if (!actual[i] && !predicted[i])
            result.tn++;
        else if (predicted[i])
            result.fp++;
        else
            result.fn++;
    }

    return result;
}

int main() {
    std::array actual{true, false, true, true, false, false};
    std::array predicted{true, false, false, true, true, false};

    auto result = evaluate(actual, predicted);

    std::println("TP: {}  FP: {}", result.tp, result.fp);
    std::println("FN: {}  TN: {}", result.fn, result.tn);
}
