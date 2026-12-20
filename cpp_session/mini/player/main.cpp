#include "player.hpp"
#include <vector>
#include <memory>

// Pass by reference to accept ANY class implementing IDamageable
void hitTarget(game::IDamageable& target, int damage) {
    if (target.isAlive()) {
        target.takeDamage(damage);
    }
}

int main() {
    // 1. Direct usage via reference
    game::Player hero("Delicious jr", 100);
    game::Crate box(20);

    hitTarget(hero, 15);
    hitTarget(box, 10);

    // 2. Storing mixed types in one container via smart pointers
    std::vector<std::unique_ptr<game::IDamageable>> targets;
    targets.push_back(std::make_unique<game::Player>("Sam", 80));
    targets.push_back(std::make_unique<game::Crate>(50));

    for (const auto& t : targets) {
        t->takeDamage(25);
    }

    return 0;
}
