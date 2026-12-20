#include <memory>
#include <print>
#include <string>

struct Device {
    std::string name;
};

int main() {
    auto owner = std::make_shared<Device>("Camera");
    std::weak_ptr<Device> observer = owner;

    if (auto device = observer.lock())
        std::println("Connected: {}", device->name);

    owner.reset();

    if (auto device = observer.lock())
        std::println("Connected: {}", device->name);
    else
        std::println("Device released");
}
