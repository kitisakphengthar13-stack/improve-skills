#include <iostream>
#include <string>
#include <optional>

std::optional<float> call(std::string con) {
    if (con.size() > 3) {
        std::cout << "String length is greater than 3.\n";
        return std::nullopt;
    }
    else if (con != "no") {
        long i = 10;
        long j = 11;
        long k = 12;

        float result = i * j * k;
        return result;
    }
    else {
        return std::nullopt;
    }
}

int main() {
    if (auto result = call("yes"); result) {
        std::cout << *result << "\n";
    }
}