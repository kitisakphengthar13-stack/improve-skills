#include <print>

// 1. REFERENCE (nickname) -> Can edit 'money' directly
void add_bonus_ref(int& ref_money) {
    ref_money += 100;
}

// 2. POINTER (address holder) -> Needs '*' to edit 'money'
void add_bonus_ptr(int* ptr_money) {
    *ptr_money += 100;
}

// 3. CONST REFERENCE (read-only nickname) -> Cannot edit 'money' inside here
void check_money_ref(const int& view_money) {
    // view_money += 100; // ERROR! Locked from editing
    std::println("Inside check_money_ref (read-only): {}", view_money);
}

// 4. CONST POINTER (read-only address holder) -> Needs '*' to read, cannot edit
void check_money_ptr(const int* view_money) {
    // *view_money += 100; // ERROR! Locked from editing
    std::println("Inside check_money_ptr (read-only): {}", *view_money);
}

// 5. NORMAL VALUE (private copy) -> Edits only the local copy, NOT 'money' in main()
void add_bonus_copy(int copy_money) {
    copy_money += 100; // Becomes 800 inside here, then thrown away when function ends
    std::println("Inside add_bonus_copy (local copy): {}", copy_money);
}

int main() {
    int money = 100;

    // '&' next to type = NICKNAME
    int& nickname = money;
    nickname = 200;

    // '*' next to type = ADDRESS HOLDER
    int* address_holder = &money;
    *address_holder = 500;

    // Calling all 5 functions
    add_bonus_ref(money);          // Edits 'money' to 600
    add_bonus_ptr(&money);         // Edits 'money' to 700
    check_money_ref(money);        // Reads 700 via reference
    check_money_ptr(&money);       // Reads 700 via pointer
    add_bonus_copy(money);         // Prints 800 inside, but 'money' stays 700!

    std::println("money: {}", money);                          // Still prints 700!
    std::println("nickname: {}", nickname);                    // Prints 700
    std::println("address_holder: {}", (void*)address_holder); // Prints RAM address

    return 0;
}
