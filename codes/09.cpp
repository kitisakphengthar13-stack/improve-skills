#include <chrono>
#include <print>
#include <locale>

// Type aliases and using declaration
using Clock = std::chrono::steady_clock;
using Duration = std::chrono::duration<double>;
using Locale = std::locale;
using std::println;

// Measure function execution time
template <typename Func>
auto time_catch(Func func) {
    auto start = Clock::now();

    auto result = func();

    auto end = Clock::now();
    auto elapsed = Duration(end - start);

    println("Elapsed: {} seconds", elapsed.count());

    return result;
}

// Compute the sum of integers
long long compute() {
    long long result = 0;

    for (int i = 0; i < 1'000'000; i++) {
        result += i;
    }

    return result;
}

int main() {
    // Execute and measure computation time
    auto result = time_catch(compute);

    // Format the result with thousands separators
    Locale::global(Locale("en-US"));
    println("Result: {:L}", result);

    return 0;
}