#include <algorithm>
#include <iterator>
#include <print>
#include <set>
#include <vector>

int main() {
    std::set<int> a{1, 2, 3, 4, 5};
    std::set<int> b{3, 5, 7, 9};
    std::vector<int> result;

    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(),
        std::back_inserter(result));

    for (auto value : result)
        std::println("{}", value);
}
