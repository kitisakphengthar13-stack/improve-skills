#include <cstddef>
#include <functional>
#include <limits>
#include <print>
#include <queue>
#include <utility>
#include <vector>

struct Edge {
    std::size_t target;
    double weight;
};

std::vector<double> shortest_paths(const std::vector<std::vector<Edge>>& graph, std::size_t start) {
    using Entry = std::pair<double, std::size_t>;

    std::vector<double> distance(graph.size(), std::numeric_limits<double>::infinity());
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;

    distance.at(start) = 0;
    pending.emplace(0, start);

    // Dijkstra requires non-negative edge weights.
    while (!pending.empty()) {
        auto [cost, node] = pending.top();
        pending.pop();

        if (cost > distance[node])
            continue;

        for (const auto& edge : graph[node]) {
            double next_cost = cost + edge.weight;

            if (next_cost < distance[edge.target]) {
                distance[edge.target] = next_cost;
                pending.emplace(next_cost, edge.target);
            }
        }
    }

    return distance;
}

int main() {
    std::vector<std::vector<Edge>> graph{
        {{1, 4}, {2, 1}}, {{3, 1}}, {{1, 2}, {3, 5}}, {}
    };

    auto distance = shortest_paths(graph, 0);

    for (std::size_t i = 0; i < distance.size(); i++)
        std::println("Node {}: {}", i, distance[i]);
}
