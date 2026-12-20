#include <print>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

struct Measurement {
    double value;
};

struct Alarm {
    std::string message;
};

using Message = std::variant<Measurement, Alarm>;

int main() {
    std::vector<Message> messages{Measurement{23.5}, Alarm{"High temperature"}, Measurement{25.0}};

    for (const auto& message : messages) {
        std::visit([](const auto& value) {
            using dtype = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<dtype, Measurement>)
                std::println("Measurement: {:.1f}", value.value);
            else
                std::println("Alarm: {}", value.message);
        }, message);
    }
}
