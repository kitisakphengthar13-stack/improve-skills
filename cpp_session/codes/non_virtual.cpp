#include <print>

class Animal {
public:
    void sound() {
        std::println("Animal sound");
    }
};

class Dog : public Animal {
public:
    void sound() {
        std::println("Woof!");
    }
};

int main() {
    Dog dog;

    Animal* ptr1 = &dog;
    Dog* ptr2 = &dog;

    ptr1->sound();
    ptr2->sound();
    dog.sound();
}