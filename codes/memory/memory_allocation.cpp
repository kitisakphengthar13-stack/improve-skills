#include <print>

// Passing an array to a function
void compute(int* data, int size) {
    for (int i = 0; i < size; i++) {
        data[i] *= 10;
    }
}

int main() {
    // Contiguous memory
    int cm[]{ 10, 20, 30, 40, 50 };
    std::println("Contiguous memory: {}", cm);

    // Stack allocation
    constexpr int stack_size = 5;
    int sa[stack_size]{};
    std::println("Stack array: {}", sa);

    // Heap allocation
    int heap_size = 5;
    int* ha = new int[heap_size] {};

    delete[] ha;

    // Array initialization
    int a[5];              // Uninitialized local array
    int b[5]{};            // Zero initialization
    int c[5]{ 1, 2, 3 };     // Partial initialization
    int d[]{ 1, 2, 3 };      // Automatic size deduction

    std::println("Array B: {}", b);
    std::println("Array C: {}", c);
    std::println("Array D: {}", d);

    // Array and pointer
    int numbers[]{ 10, 20, 30, 40, 50 };
    int* ptr = numbers;

    // Access array elements
    std::println("Array access: {}", numbers[2]);
    std::println("Pointer access: {}", *(ptr + 2));

    // Modify array through a function
    compute(numbers, 5);
    std::println("Computed array: {}", numbers);

    return 0;
}