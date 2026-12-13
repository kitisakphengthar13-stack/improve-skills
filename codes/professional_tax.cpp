#include <print>
#include <vector>

// 1. Read-only big type ('const &') + small type (plain 'int') -> Returns new result
int calculate_total(const std::vector<int>& prices, int tax) {
    int total = 0;
    for (int price : prices) {
        total += price;
    }
    return total + tax;
}

// 2. Modifying a variable directly -> Plain '&' (no 'const')
void add_tip(int& total, int tip) {
    total += tip;
}

int main() {
    std::vector<int> cart = {100, 200, 300};
    int tax = 50;

    int final_bill = calculate_total(cart, tax); // 650
    add_tip(final_bill, 20);                     // 670

    std::println("Final bill: {}", final_bill);
    return 0;
}
