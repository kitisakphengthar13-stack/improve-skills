#include <algorithm>
#include <print>
#include <utility>
#include <vector>

std::vector<std::pair<int, int>> merge_intervals(std::vector<std::pair<int, int>> intervals) {
    std::sort(intervals.begin(), intervals.end());

    std::vector<std::pair<int, int>> result;

    for (const auto& interval : intervals) {
        if (result.empty() || interval.first > result.back().second)
            result.push_back(interval);
        else
            result.back().second = std::max(result.back().second, interval.second);
    }

    return result;
}

int main() {
    std::vector<std::pair<int, int>> intervals{{5, 8}, {1, 3}, {2, 6}, {10, 12}};

    for (const auto& [start, end] : merge_intervals(intervals))
        std::println("[{}, {}]", start, end);
}
