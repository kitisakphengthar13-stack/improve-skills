#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>

namespace fs = std::filesystem;
using json = nlohmann::json;

const fs::path root = PROJECT_ROOT;

int main() {
    fs::path path = root / "data" / "json.json";

    json data = {
        { "name", "Fern" },
        { "active", true },
        { "skills",{ "Python", "C++", "AI" } }
    };

    std::ofstream file(path);
    file << data.dump(4);
}