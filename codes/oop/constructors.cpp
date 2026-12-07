#include <iostream>

class Rectangle {
public:
    int width;
    int height;

    Rectangle(int w, int h) : width(w), height(h) {}

    int area() const {
        return width * height;
    }
};

int main() {
    Rectangle obj(10, 5);

    std::cout << obj.width << '\n';
    std::cout << obj.height << '\n';
    std::cout << obj.area() << '\n';

    return 0;
}