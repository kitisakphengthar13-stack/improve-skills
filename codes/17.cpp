#include <print>
#include <vector>
#include <array>
#include <valarray>
#include <span>

int main() {
    // Vector: dynamic size
    std::vector<int> v{ 10, 20, 30 };
    v.push_back(40);
    std::println("Vector: {}", v);

    // Array: fixed size
    std::array<int, 3> a{ 10, 20, 30 };
    a[0] = 100;
    std::println("Array: {}", a);

    // Valarray: element-wise calculation
    std::valarray<int> va{ 10, 20, 30 };
    va += 2;
    std::println("Valarray: {}", va);

    // Span: non-owning view
    std::span<int> s(v);
    s[0] = 100;
    std::println("Span: {}", s);
    std::println("Vector: {}", v);

    return 0;
}
