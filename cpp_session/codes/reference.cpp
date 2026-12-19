#include <print>
#include <vector>

// Without Reference it will makes a brand-new copy in RAM
void by_copy(std::vector<int> a) {
    std::println("Inslide by copy: {}",
        static_cast<const void*>(a.data()));
}

// With Reference it will uses the exact same RAM address
void by_ref(const std::vector<int>& a) {
    std::println("Inside by_ref: {}",
        static_cast<const void*>(a.data()));
}

int main() {
    std::vector<int> my_vector = {1, 2, 3, 4, 5};
    std::println("In main(): {}",
        static_cast<const void*>(my_vector.data()));
    by_copy(my_vector);
    by_ref(my_vector);

    return 0;
}