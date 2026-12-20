#include <array>
#include <cstdint>
#include <print>
#include <span>

std::uint32_t crc32(std::span<const std::uint8_t> bytes) {
    std::uint32_t crc = 0xFFFFFFFFu;

    for (auto byte : bytes) {
        crc ^= byte;

        for (int bit = 0; bit < 8; bit++) {
            if (crc & 1u)
                crc = (crc >> 1) ^ 0xEDB88320u;
            else
                crc >>= 1;
        }
    }

    return crc ^ 0xFFFFFFFFu;
}

int main() {
    std::array<std::uint8_t, 9> bytes{'1', '2', '3', '4', '5', '6', '7', '8', '9'};

    std::println("CRC-32: {:08X}", crc32(bytes));
}
