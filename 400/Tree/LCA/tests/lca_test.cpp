// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/Tree/LCA/tests/lca_test.cpp
#include <cassert>

#define MAX_V 16
#define MAX_LOG_V 5
#include "../LCA.cpp"

int main() {
    for (int v = 0; v < MAX_V; ++v) G[v].clear();
    auto add_edge = [](int a, int b) { G[a].push_back(b); G[b].push_back(a); };
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 3);
    add_edge(1, 4);
    add_edge(2, 5);
    add_edge(2, 6);

    root = 0;
    init(7);
    assert(lca(3, 4) == 1);      // sibling nodes
    assert(lca(3, 6) == 0);      // nodes in different subtrees
    assert(lca(2, 6) == 2);      // one endpoint is the ancestor
    assert(lca(5, 5) == 5);      // identical nodes
}
