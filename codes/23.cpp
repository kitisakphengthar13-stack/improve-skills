#include <iostream>
#include <vector>
#include <algorithm>

class IsEven {
public:
    bool operator()(int x) const {
        return x % 2 == 0;
    }
};

int main() {
    std::vector<int> data = { 1, 2, 3, 4, 5, 6 };

    auto end = std::remove_if(
        data.begin(),
        data.end(),
        IsEven()
    );

    data.erase(end, data.end());

    for (const auto& value : data) {
        std::cout << value << ' ';
    }
}