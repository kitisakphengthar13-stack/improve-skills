#include "player.hpp"
#include <iostream>

namespace game {
    Player::Player(std::string name, int health)
        : name_(std::move(name)), health_(health) {
    }

    void Player::takeDamage(int amount) {
        health_ -= amount;
        if (health_ < 0) health_ = 0;
        std::cout << name_ << " took " << amount << " damage!\n";
    }

    bool Player::isAlive() const {
        return health_ > 0;
    }

    Crate::Crate(int durability) : durability_(durability) {}

    void Crate::takeDamage(int amount) {
        durability_ -= amount;
        std::cout << "Crate splintered! Durability left: " << durability_ << "\n";
    }

    bool Crate::isAlive() const {
        return durability_ > 0;
    }

} // namespace game
