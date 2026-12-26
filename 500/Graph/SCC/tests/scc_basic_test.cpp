// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/500/Graph/SCC/tests/scc_basic_test.cpp
#include <cassert>

#include "../basic.cpp"

int main() {
    SCCGraph scc(6);
    scc.add_edge(1, 2);
    scc.add_edge(2, 3);
    scc.add_edge(3, 1);  // {1, 2, 3}
    scc.add_edge(3, 4);
    scc.add_edge(4, 5);
    scc.add_edge(5, 4);  // {4, 5}

    assert(scc.build() == 3);  // {1,2,3}, {4,5}, {6}
    assert(scc.component(1) == scc.component(2));
    assert(scc.component(2) == scc.component(3));
    assert(scc.component(4) == scc.component(5));
    assert(scc.component(1) != scc.component(4));
    assert(scc.component(6) != scc.component(1));
}
