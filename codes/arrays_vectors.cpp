#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

auto vector(int n) {
    if (n == 1) {
        std::vector<double> vec = { 10, 20, 30 };
        vec.push_back(40);
        return vec;
    }
    else {
        std::vector<double> vec(n);

        for (auto& x : vec)
            x = double(std::rand()) / RAND_MAX;

        return vec;
    }
}

void copy_list() {
    long double array[5] = {
        121.2445678912345L,
        234.5678912345678L,
        345.6789123456789L,
        456.7891234567891L,
        567.8912345678912L
    };

    std::cout << array << "\n" << sizeof(array) << "\n";
}

void _string() {
    char str[12] = "Hello World";
    str[4] = 'a';

    std::cout << str << "\n" << sizeof(str) << "\n";
}

std::vector<long double> cal_loop(int n) {
    std::vector<long double> num = { 10.50L, 1.53L, 3.41L };

    for (int i = 0; i < n; i++) {
        for (auto& x : num) {
            x += 2.5L;
            x *= 1.59L;
            x /= 1.5L;
        }
    }

    return num;
}

int main() {
    auto vec = vector(10);

    for (auto x : vec)
        std::cout << x << "\n";

    copy_list();
    _string();

    for (auto x : cal_loop(100))
        std::cout << x << "\n";
}