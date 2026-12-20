#include <cstddef>
#include <optional>
#include <print>
#include <queue>
#include <vector>

std::optional<std::vector<std::size_t>> topological_sort(
    const std::vector<std::vector<std::size_t>>& graph) {
    std::vector<std::size_t> indegree(graph.size(), 0);
    std::queue<std::size_t> pending;
    std::vector<std::size_t> order;

    for (const auto& neighbors : graph) {
        for (auto neighbor : neighbors)
            indegree[neighbor]++;
    }

    for (std::size_t i = 0; i < graph.size(); i++) {
        if (indegree[i] == 0)
            pending.push(i);
    }

    while (!pending.empty()) {
        auto node = pending.front();
        pending.pop();
        order.push_back(node);

        for (auto neighbor : graph[node]) {
            if (--indegree[neighbor] == 0)
                pending.push(neighbor);
        }
    }

    if (order.size() != graph.size())
        return std::nullopt;

    return order;
}

int main() {
    std::vector<std::vector<std::size_t>> graph{{2}, {2, 3}, {4}, {4}, {}};

    if (auto order = topological_sort(graph)) {
        for (auto node : *order)
            std::println("Task {}", node);
    }
    else {
        std::println("Graph contains a cycle");
    }
}
