#include <memory>
#include <print>
#include <string>
#include <utility>

struct Sensor {
    std::string name;
    double value;
};

int main() {
    auto source = std::make_unique<Sensor>("Temperature", 27.5);

    std::println("Source: {} = {}", source->name, source->value);

    auto receiver = std::move(source);

    std::println("Source owns sensor: {}", static_cast<bool>(source));
    std::println("Receiver: {} = {}", receiver->name, receiver->value);
}
