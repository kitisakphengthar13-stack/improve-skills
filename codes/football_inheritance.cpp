#include <print>

// Mother (Base) Class
class Player {
private:
    int contractId = 101;    // Locked: ONLY Player (club admin) can touch this

protected:
    int stamina = 100;       // Shared: Player AND specific positions can touch this

public:
    // Non-virtual helper: Positions use this as-is to read contractId safely
    int getContractId() const {
        return contractId;
    }

    // Virtual function: Each position replaces this with its own match action
    virtual void playAction() const {
        std::println("[Player] Jogging on the pitch (Stamina: {}, ID: {})", stamina, contractId);
    }

    // Always add a virtual destructor to a base class with virtual functions
    virtual compl Player() = default;
};

// Child (Derived) Class 1
class Striker: public Player {
public:
    void playAction() const override {
        // stamina is 'protected', so Striker can read it directly
        std::println("[Striker] Shoots at goal! (Stamina: {}, ID: {})", stamina, getContractId());
    }
};

// Child (Derived) Class 2
class Midfielder: public Player {
    void playAction() const override {
        std::println("[Midfielder] Pass the ball with a varied tempo (Stamina: {}, ID: {})", stamina, getContractId());
    }
};

// Child (Dervied) Class 3
class Defender: public Player {
    void playAction() const override {
        std::println("[Defender] Execute a fast, direct press against the opponent. (Stamina: {}, ID: {})", stamina, getContractId());
    }
};

// Child (Derived) Class 4
class Goalkeeper: public Player {
public:
    void playAction() const override {
        std::println("[Goalkeeper] Dives to make a save! (Stamina: {}, ID: {})", stamina, getContractId());
    }
};

// Polymorphic function: Works for ANY position on the team
void startPlay(const Player& athlete) {
    athlete.playAction(); // Calls Striker's or Goalkeeper's override automatically
}

int main() {
    Player benchPlayer;
    Striker striker;
    Goalkeeper keeper;

    startPlay(benchPlayer); // Output: [Player] Jogging on the pitch (Stamina: 100, ID: 101)
    startPlay(striker);     // Output: [Striker] Shoots at goal! (Stamina: 100, ID: 101)
    startPlay(keeper);      // Output: [Goalkeeper] Dives to make a save! (Stamina: 100, ID: 101)

    return 0;
}
