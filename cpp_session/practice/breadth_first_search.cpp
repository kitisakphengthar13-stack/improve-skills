#include <cstddef>
#include <print>
#include <queue>
#include <vector>

std::vector<int> bfs(const std::vector<std::vector<std::size_t>>& graph, std::size_t start) {
    std::vector<int> distance(graph.size(), -1);
    std::queue<std::size_t> pending;

    distance.at(start) = 0;
    pending.push(start);

    while (!pending.empty()) {
        auto node = pending.front();
        pending.pop();

        for (auto neighbor : graph[node]) {
            if (distance[neighbor] != -1)
                continue;

            distance[neighbor] = distance[node] + 1;
            pending.push(neighbor);
        }
    }

    return distance;
}

int main() {
    std::vector<std::vector<std::size_t>> graph{
        {1, 2}, {0, 3}, {0, 4}, {1, 4}, {2, 3}, {}
    };

    auto distance = bfs(graph, 0);

    for (std::size_t i = 0; i < distance.size(); i++) {
        if (distance[i] == -1)
            std::println("Node {}: Unreachable", i);
        else
            std::println("Node {}: {} edges from start", i, distance[i]);
    }
}
