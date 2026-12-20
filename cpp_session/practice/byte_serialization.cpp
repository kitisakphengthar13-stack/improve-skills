#include <array>
#include <cstddef>
#include <cstdint>
#include <print>

std::array<std::uint8_t, 4> serialize(std::uint32_t value) {
    std::array<std::uint8_t, 4> bytes{};

    for (std::size_t i = 0; i < bytes.size(); i++)
        bytes[i] = static_cast<std::uint8_t>(value >> (8 * (bytes.size() - i - 1)));

    return bytes;
}

std::uint32_t deserialize(const std::array<std::uint8_t, 4>& bytes) {
    std::uint32_t value = 0;

    for (auto byte : bytes)
        value = (value << 8) | byte;

    return value;
}

int main() {
    auto bytes = serialize(0x12345678u);

    for (auto byte : bytes)
        std::print("{:02X} ", static_cast<unsigned int>(byte));

    std::println();
    std::println("Restored: {:08X}", deserialize(bytes));
}
