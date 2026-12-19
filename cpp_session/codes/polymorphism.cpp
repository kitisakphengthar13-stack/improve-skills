#include <print>

class Animal {
public:
    void eat() {
        std::println("Eating");
    }

    virtual void sound() {
        std::println("Animal sound");
    }

    virtual void move() {
        std::println("Moving");
    }

    void age() {
        std::println("About 10 years");
    }
};

class Dog : public Animal {
public:
    // Replace the original behavior
    void sound() override {
        std::println("Woof!");
    }

    // Extend the original behavior
    void move() override {
        Animal::move();
        std::println("Running on four legs");
    }

    // Add a new method
    void play() {
        std::println("Playing");
    }
};

class Cat : public Animal {
public:
    void sound() override {
        std::println("MEOW!");
    }

    void move() override {
        Animal::move();
        std::println("Running faster than dog");
    }
};

int main() {
    Dog dog;
    Cat cat;

    std::println("--- Dog ---");
    dog.eat();
    dog.sound();
    dog.move();
    dog.play();
    dog.age();

    std::println("\n--- Cat ---");
    cat.eat();
    cat.sound();
    cat.move();
    cat.age();

    return 0;
}