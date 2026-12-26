// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/Graph/Dijkstra/tests/dijkstra_test.cpp
#include <cassert>

#define main dijkstra_example_main
#include "../dijkstra.cpp"
#undef main

int main() {
    vector<vector<pair<int, ll>>> graph(6);
    auto add_edge = [&](int a, int b, ll cost) {
        graph[a].push_back({b, cost});
        graph[b].push_back({a, cost});
    };
    add_edge(1, 2, 4);
    add_edge(1, 3, 1);
    add_edge(3, 2, 2);
    add_edge(2, 4, 1);
    add_edge(3, 4, 8);
    // Vertex 5 is intentionally unreachable.

    const auto distance = dijkstra(graph, 1);
    assert(distance[1] == 0);
    assert(distance[2] == 3);  // 1 -> 3 -> 2 beats direct edge 1 -> 2
    assert(distance[4] == 4);
    assert(distance[5] == -1);
}
