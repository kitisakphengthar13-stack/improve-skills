#include <iostream>

int main() {
    int a = 10;
    int b = a++;

    int c = 10;
    int d = ++c;

    int e = 10;
    int f = e--;

    int g = 10;
    int h = --g;

    std::cout << "a: " << a << ", b: " << b << "\n";
    std::cout << "c: " << c << ", d: " << d << "\n";
    std::cout << "e: " << e << ", f: " << f << "\n";
    std::cout << "g: " << g << ", h: " << h << "\n";
}