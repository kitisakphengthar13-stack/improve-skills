#include "sui.hpp"
#include <print>

using football::Football;
using std::println;

int main() {
    Football fbl("Neymar Jr");

    println("Player: {}", fbl.player());
    println("Shoot: {}", fbl.shoot());
    println("Strength: {}", fbl.strength());
    println("Weakness: {}", fbl.weakness());

    return 0;
}