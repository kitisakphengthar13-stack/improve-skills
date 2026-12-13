#include <print>

class Animal {
public:
    virtual void sound() {
        std::println("Animal sound");
    }
};

class Dog : public Animal {
public:
    void sound() override {
        std::println("Woof!");
    }
};

int main() {
    Dog dog;
    Animal* ptr = &dog;

    ptr->sound();
}