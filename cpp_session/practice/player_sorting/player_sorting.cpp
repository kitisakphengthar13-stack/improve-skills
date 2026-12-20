#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct Player {
    std::string name;
    int goals;
};

int main() {
    std::vector<Player> players{
        {"Player A", 12},
        {"Player B", 20},
        {"Player C", 8},
        {"Player D", 15}
    };

    std::sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
        return a.goals > b.goals;
    });

    for (const auto& player : players)
        std::println("{}: {}", player.name, player.goals);
}
