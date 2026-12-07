#pragma once

#include <string>
#include <unordered_map>

namespace football {
    class Football {
    public:
        Football(const std::string& name);

        std::string player();
        std::string shoot();
        std::string strength();
        std::string weakness();

    private:
        struct Profile {
            std::string shoot;
            std::string strength;
            std::string weakness;
        };

        static const std::unordered_map<std::string, Profile> catalog;

        std::string name;
        Profile profile;
    };
}