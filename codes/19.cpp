#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>

namespace fs = std::filesystem;
using json = nlohmann::json;

const fs::path root = fs::path(__FILE__).parent_path();

int main() {
    fs::path path = root / ".." / "data" / "json.json";

    json data = {
        { "name", "Fern" },
        { "active", true },
        { "skills",{ "Python", "C++", "AI" } }
    };

    std::ofstream file(path);
    file << data.dump(4);
}