// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/720ee82f43be87cf1b7d457e4f7609bdb3429c13/400/Graph/FunctionalGraph/orbit.cpp
// 関数グラフ（固定始点・0-indexed）の軌道、前置部、周期。
// f[v] は v の唯一の行き先。全要素・始点 s は 0..N-1、N>=1。
// make_orbit: O(N) 時間・空間、kth: O(1) 時間。
// 使い方: auto orb = make_orbit(f, s); int v = orb.kth(k);
#include <cassert>
#include <climits>
#include <utility>
#include <vector>

struct Orbit {
    std::vector<int> path; // 最初の再訪の直前まで（時刻0から）
    int mu;                // 前置部の長さ（周期の入口の時刻）
    int d;                 // 周期の長さ（1以上）

    // f^k(s) を返す。k>=0（0回なら始点）。
    int kth(long long k) const {
        assert(k >= 0);
        if (k >= mu) k = mu + (k - mu) % d;
        return path[static_cast<int>(k)];
    }
};

inline Orbit make_orbit(const std::vector<int>& f, int s) {
    assert(!f.empty() && f.size() <= INT_MAX);
    const int n = static_cast<int>(f.size());
    assert(0 <= s && s < n);
    std::vector<int> vis(n, -1), path;
    int v = s;
    while (vis[v] == -1) {
        vis[v] = static_cast<int>(path.size());
        path.push_back(v);
        v = f[v];
        assert(0 <= v && v < n);
    }
    const int mu = vis[v];
    const int d = static_cast<int>(path.size()) - mu;
    return {std::move(path), mu, d};
}
