#include <print>

bool is_prime(int number) {
    if (number < 2)
        return false;

    for (int i = 2; i <= number / i; i++) {
        if (number % i == 0)
            return false;
    }

    return true;
}

int main() {
    for (int number = 1; number <= 30; number++) {
        if (is_prime(number))
            std::println("{}", number);
    }
}
