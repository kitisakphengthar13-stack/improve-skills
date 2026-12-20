#pragma once
#include <string>

namespace game {
    class IDamageable {
    public:
        virtual compl IDamageable() = default; // Always include a virtual destructor
        virtual void takeDamage(int amount) = 0; // Pure virtual function
        virtual bool isAlive() const = 0;
    };

    class Player : public IDamageable {
    public:
        Player(std::string name, int health);

        void takeDamage(int amount) override;
        bool isAlive() const override;

    private:
        std::string name_;
        int health_;
    };

    class Crate : public IDamageable {
    public:
        explicit Crate(int durability);

        void takeDamage(int amount) override;
        bool isAlive() const override;

    private:
        int durability_;
    };

} // namespace game
