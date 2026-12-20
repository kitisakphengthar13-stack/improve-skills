#include <print>

int main() {
    unsigned int read = 1u << 0;
    unsigned int write = 1u << 1;
    unsigned int execute = 1u << 2;

    unsigned int permissions = read | write;

    std::println("Read: {}", (permissions & read) != 0);
    std::println("Execute: {}", (permissions & execute) != 0);

    permissions |= execute;
    permissions &= ~write;

    std::println("Write: {}", (permissions & write) != 0);
    std::println("Execute: {}", (permissions & execute) != 0);
}
