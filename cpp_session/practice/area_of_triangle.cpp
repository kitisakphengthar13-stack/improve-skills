#include <iostream>

template<typename T>
int reactangle(const T& a, const T& b) {
    return a * b;
}

int main() {
    float length;
    float width;

    std::cout << "Enter the length of the rectangle: ";
    std::cin >> length;
    std::cout << "Enter the width of the rectangle: ";
    std::cin >> width;
    std::cout << std::endl;

    std::cout << "The area of the rectangle is: "
    << reactangle(length, width);

}