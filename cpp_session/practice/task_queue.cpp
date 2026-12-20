#include <print>
#include <queue>
#include <string>

int main() {
    std::queue<std::string> tasks;

    tasks.push("Read input");
    tasks.push("Process data");
    tasks.push("Save output");

    while (!tasks.empty()) {
        std::println("{}", tasks.front());
        tasks.pop();
    }
}
