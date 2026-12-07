#include <filesystem>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

namespace fs = std::filesystem;
using json = nlohmann::json;

const fs::path root = PROJECT_ROOT;

int main() {
    fs::path path = root / "data" / "json.json";

    std::ifstream file(path);
    json data = json::parse(file);

    for (const auto& [key, value] : data.items()) {
        std::cout << key << ": " << value << '\n';
    }
}