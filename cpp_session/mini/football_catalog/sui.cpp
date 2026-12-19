#include "sui.hpp"

namespace football {

    // Player catalog
    const std::unordered_map<std::string, Football::Profile>
        Football::catalog = {
            { "Lionel Messi",{ "Curved shot", "Dribbling", "Heading" } },
            { "Cristiano Ronaldo",{ "Power shot", "Finishing", "Defending" } },
            { "Neymar Jr",{ "Placed shot", "Skills", "Physicality" } }
    };

    // Initialize player from catalog
    Football::Football(const std::string& name)
        : name(name), profile(catalog.at(name)) {
    }

    std::string Football::player() {
        return name;
    }

    std::string Football::shoot() {
        return profile.shoot;
    }

    std::string Football::strength() {
        return profile.strength;
    }

    std::string Football::weakness() {
        return profile.weakness;
    }
}