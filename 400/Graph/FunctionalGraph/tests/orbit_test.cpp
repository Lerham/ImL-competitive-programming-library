// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/720ee82f43be87cf1b7d457e4f7609bdb3429c13/400/Graph/FunctionalGraph/tests/orbit_test.cpp
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>
#include "../orbit.cpp"

static int by_doubling(std::vector<int> f, int s, long long k) {
    while (k > 0) {
        if (k & 1LL) s = f[s];
        std::vector<int> next(f.size());
        for (int i = 0; i < (int)f.size(); ++i) next[i] = f[f[i]];
        f.swap(next);
        k >>= 1;
    }
    return s;
}

int main() {
    {
        auto o = make_orbit({3, 3, 0, 1}, 0);
        assert((o.path == std::vector<int>{0, 3, 1}));
        assert(o.mu == 1 && o.d == 2);
        assert(o.kth(0) == 0 && o.kth(100) == 1);
    }
    {
        auto o = make_orbit({1, 2, 0}, 1);
        assert(o.mu == 0 && o.d == 3);
        assert(o.kth(0) == 1 && o.kth(3) == 1);
    }
    {
        auto o = make_orbit({0}, 0);
        assert(o.mu == 0 && o.d == 1 && o.kth(LLONG_MAX) == 0);
    }
    {
        auto o = make_orbit({0, 2, 3, 3}, 1);
        assert(o.mu == 2 && o.d == 1 && o.kth(LLONG_MAX) == 3);
    }
    long long checks = 0;
    for (int n = 1; n <= 5; ++n) {
        int graph_count = 1;
        for (int i = 0; i < n; ++i) graph_count *= n;
        for (int code = 0; code < graph_count; ++code) {
            std::vector<int> f(n);
            int x = code;
            for (int& v : f) { v = x % n; x /= n; }
            for (int s = 0; s < n; ++s) {
                auto o = make_orbit(f, s);
                std::vector<int> seen(n, -1);
                int v = s, t = 0;
                while (seen[v] == -1) {
                    assert(o.path.at(t) == v);
                    seen[v] = t++;
                    v = f[v];
                }
                assert(o.mu == seen[v] && o.d == t - seen[v]);
                assert((int)o.path.size() == t);
                v = s;
                for (int k = 0; k <= 100; ++k) {
                    assert(o.kth(k) == v);
                    v = f[v];
                    ++checks;
                }
                assert(o.kth(LLONG_MAX) == by_doubling(f, s, LLONG_MAX));
                ++checks;
            }
        }
    }
    std::cout << checks << " query checks passed\n";
}
