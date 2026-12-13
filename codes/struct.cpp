#include <string>
#include <print>
#include <vector>

struct S {
    std::string name;
    int num;
    std::vector<std::string> words{};
};

S g() {
    std::string t{ "hello" };
    int u{ 42 };
    std::vector<std::string> w{ "Hello", "Hola", "Hi" };

    return { t, u, w };
}

int main() {
    S s = g();

    std::println("{} {} {}", s.name, s.num, s.words);
}