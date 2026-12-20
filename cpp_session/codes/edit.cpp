#include <iostream>
#include <vector>
#include <print>
#include <limits>
#include <utility>
#include <array>

void i() {
    int* ptr = new int{ 10 };

    std::println("Value:           {}", *ptr);
    std::println("Pointer address: {}", static_cast<void*>(&ptr));
    std::println("Target address:  {}", static_cast<void*>(ptr));

    delete ptr;
    ptr = nullptr;

    std::println("After delete:    {}", static_cast<void*>(ptr));
}

void ii() {
    std::vector<int> vct{ 1, 2, 3, 4, 5 };

    std::vector<int> a = vct;   // Copy
    std::vector<int>& b = vct;  // Reference
    std::vector<int>* c = &b;   // Pointer

    b[0] = 100;
    (*c)[1] = 200;

    std::println("Original:  {}", vct);
    std::println("Copy:      {}", a);
    std::println("Reference: {}", b);
    std::println("Pointer:   {}", *c);

    std::println("\nObject addresses");
    std::println("Original:  {}", static_cast<void*>(&vct));
    std::println("Copy:      {}", static_cast<void*>(&a));
    std::println("Reference: {}", static_cast<void*>(&b));
    std::println("Pointer:   {}", static_cast<void*>(&c));
    std::println("Target:    {}", static_cast<void*>(c));

    std::println("\nData addresses");
    std::println("Original:  {}", static_cast<void*>(vct.data()));
    std::println("Copy:      {}", static_cast<void*>(a.data()));
    std::println("Reference: {}", static_cast<void*>(b.data()));
    std::println("Pointer:   {}", static_cast<void*>(c->data()));
}

void iii() {
    int result = 10;

    int a = result;   // Copy
    int& b = result;  // Reference
    int* c = &result; // Pointer

    std::println("Original:  {}", result);
    std::println("Copy:      {}", a);
    std::println("Reference: {}", b);
    std::println("Pointer:   {}", *c);

    std::println("\nMemory addresses");
    std::println("Original:  {}", static_cast<void*>(&result));
    std::println("Copy:      {}", static_cast<void*>(&a));
    std::println("Reference: {}", static_cast<void*>(&b));
    std::println("Pointer:   {}", static_cast<void*>(&c));
    std::println("Target:    {}", static_cast<void*>(c));
}

void iv() {
    // 1. Array out of bounds
    int values[3]{ 10, 20, 30 };
    std::println("Array: {}", values[4]);
    std::println("Array: {}", values[4]);

    // 2. Uninitialized variable
    int resultx, resulty;

    int* x = &resultx;
    int* y = &resulty;

    for (int i = 0; i < 10; i++) {
        std::swap(x, y);

        int result = *x + *y;

        std::println(
            "Iteration: {}\n"
            "X Address: {}, Value: {}\n"
            "Y Address: {}, Value: {}\n"
            "Result Address: {}, Value: {}\n",
            i,
            static_cast<void*>(x), *x,
            static_cast<void*>(y), *y,
            static_cast<void*>(&result), result
        );
    }

    // 3. Integer division by zero
    //int a = 10;
    //int b = 0;
    //std::println("Division: {}", a / b);

    // 4. Signed integer overflow
    int maximum = std::numeric_limits<int>::max();
    maximum++;
    std::println("Overflow: {}", maximum);

    // 5. Vector out of bounds
    std::vector<int> vct{ 1, 2, 3 };
    std::println("Vector: {}", vct[-1'000]);

    // 6. Access after clear
    vct.clear();
    std::println("After clear: {}", vct[0]);

    // 7. Pop from empty vector
    vct.pop_back();

    // 8. Out-of-range exception
    std::println("At: {}", vct.at(100));

    std::println("Done");
}

void v() {
    std::vector<int> values{ 10, 20, 30, 40, 50 };

    // References
    int& a = values[0];
    int& b = values[1];
    int& c = values[2];
    int& d = values[3];
    int& e = values[4];

    // Pointers
    int* p1 = &a;
    int* p2 = &b;
    int* p3 = &c;
    int* p4 = &d;
    int* p5 = &e;

    std::println("Before: {}", values);

    // Modify values through pointers
    *p1 = 100;
    *p2 = 200;
    *p3 = 300;
    *p4 = 400;
    *p5 = 500;

    std::println("After: {}", values);

    for (int i = 0; i < values.size(); i++) {
        std::println(
            "Index: {}\n"
            "Address: {}\n"
            "Value: {}\n",
            i,
            static_cast<void*>(&values[i]),
            values[i]
        );
    }
}

void vi() {
    std::vector<int> values{ 10, 20, 30, 40, 50 };
    std::vector<int*> addresses;

    // Collect addresses
    for (int& value : values) {
        addresses.push_back(&value);
    }

    std::println("=== Before modification ===");

    for (std::size_t i = 0; i < values.size(); i++) {
        std::println(
            "Index: {}\n"
            "Original address: {}\n"
            "Stored address:   {}\n"
            "Pointer address:  {}\n"
            "Value: {}\n",
            i,
            static_cast<void*>(&values[i]),
            static_cast<void*>(addresses[i]),
            static_cast<void*>(&addresses[i]),
            *addresses[i]
        );
    }

    // Copy address
    addresses[0] = addresses[4];

    // First modification
    *addresses[0] = 999;

    std::println("=== First modification ===");
    std::println("addresses[0]: {}", *addresses[0]);
    std::println("addresses[4]: {}", *addresses[4]);
    std::println("values[4]:    {}", values[4]);

    // Second modification
    *addresses[4] = 888;

    std::println("\n=== Second modification ===");
    std::println("addresses[0]: {}", *addresses[0]);
    std::println("addresses[4]: {}", *addresses[4]);
    std::println("values[4]:    {}", values[4]);

    std::println("\n=== After modification ===");

    for (std::size_t i = 0; i < addresses.size(); i++) {
        std::println(
            "Index: {}\n"
            "Original address: {}\n"
            "Stored address:   {}\n"
            "Pointer address:  {}\n"
            "Original value:   {}\n"
            "Pointer value:    {}\n",
            i,
            static_cast<void*>(&values[i]),
            static_cast<void*>(addresses[i]),
            static_cast<void*>(&addresses[i]),
            values[i],
            *addresses[i]
        );
    }

    std::println("=== Address comparison ===");

    std::println(
        "Same stored address:  {}",
        addresses[0] == addresses[4]
    );

    std::println(
        "Same pointer address: {}",
        &addresses[0] == &addresses[4]
    );

    std::println(
        "Same original address: {}",
        addresses[0] == &values[4]
    );

    std::println("\n=== Final result ===");
    std::println("Original vector: {}", values);

    std::print("Pointer values:  ");

    for (int* ptr : addresses) {
        std::print("{} ", *ptr);
    }

    std::println("");
}

void vii() {
    // Copy
    std::array<int, 1'000> a{};
    std::array<std::array<int, 1'000>,10> copies;

    for (int i = 0; i < 10; i++) {
        copies[i] = a;
        copies[i][0] += 500;
    }

    // Pointer
    std::array<int, 1'000> c{};
    std::array<std::array<int, 1'000>*,10> pointers;

    for (int i = 0; i < 10; i++) {
        pointers[i] = &c;
        (*pointers[i])[0] += 500;
    }

    std::println("Copy: {} bytes", sizeof(a) + sizeof(copies));
    std::println("Pointer: {} bytes", sizeof(c) + sizeof(pointers));
}

int main() {
    v();

    return 0;
}