#include <iostream>

int a = 1;
int* ptr = &a;

int main() {
    std::cout << *ptr << " " << (*ptr = 2);

    return 0;
}