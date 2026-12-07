#include <iostream>
#include <string>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

int main() {
    json data = {
        { "name", "Fern" },
        { "language", "C++ Version: " + to_string(__cplusplus) },
        { "active", true }
    };

    cout << data.dump(4) << "\n";
}