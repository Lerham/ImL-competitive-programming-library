// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/5f98951ac611faa849d210a2ba1435cbc9ab155d/400/BFS.cpp
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using Graph = vector<vector<int>>;
using Matrix = vector<vector<long long>>;
const int inf = 1 << 30;
const ll INF = 1LL << 60;
const ld pi = acosl(-1.0L);
// MOD
const ll mod = 998244353;
using mint = atcoder::modint998244353;

void YesNo(bool ok) { cout << (ok ? "Yes" : "No") << '\n'; }

// 頂点番号は 1..N (N >= 1)、G.size() >= N+1、始点と辺の行き先も 1..N。
// 到達不能なら -1。O(N+M)。
vector<int> dist_bfs(int N, const Graph& G, int initial_vertex = 1) {
    vector<int> dist(N + 1, -1);
    queue<int> Q;
    dist[initial_vertex] = 0;
    Q.push(initial_vertex);
    while (!Q.empty()) {
        int pos = Q.front(); Q.pop();
        for (int to : G[pos]) {
            if (dist[to] != -1) continue;
            dist[to] = dist[pos] + 1;
            Q.push(to);
        }
    }
    return dist;
}

// 色付き辺 {to, color}。頂点は上と同じ。色は 0..is_allowed.size()-1。
// is_allowed[color] が真の辺だけ通る。
vector<int> dist_bfs(int N, const vector<vector<pair<int, int>>>& G,
                     int initial_vertex, const vector<int>& is_allowed) {
    vector<int> dist(N + 1, -1);
    queue<int> Q;
    dist[initial_vertex] = 0;
    Q.push(initial_vertex);
    while (!Q.empty()) {
        int pos = Q.front(); Q.pop();
        for (auto [to, color] : G[pos]) {
            if (!is_allowed[color] || dist[to] != -1) continue;
            dist[to] = dist[pos] + 1;
            Q.push(to);
        }
    }
    return dist;
}

// 初期頂点を全て距離0として投入する。同じ頂点が複数回あっても1回のみ。
// starts の要素は 1..N が前提。空なら全頂点に -1。O(N+M+|starts|)。
vector<int> dist_bfs_multi(int N, const Graph& G, const vector<int>& starts) {
    vector<int> dist(N + 1, -1);
    queue<int> Q;
    for (int s : starts) {
        if (dist[s] != -1) continue;
        dist[s] = 0;
        Q.push(s);
    }
    while (!Q.empty()) {
        int pos = Q.front(); Q.pop();
        for (int to : G[pos]) {
            if (dist[to] != -1) continue;
            dist[to] = dist[pos] + 1;
            Q.push(to);
        }
    }
    return dist;
}

// マス目は長方形・0-indexed。'.' のマスを上下左右に移動。
// starts の有効な '.' だけから探索。重複・無効始点は無視。O(HW+|starts|)。
vector<vector<int>> dist_grid_bfs(const vector<string>& grid,
                                  const vector<pair<int,int>>& starts) {
    int H = (int)grid.size();
    int W = H == 0 ? 0 : (int)grid[0].size();
    vector<vector<int>> dist(H, vector<int>(W, -1));
    queue<pair<int,int>> Q;
    auto inside = [&](int r, int c) {
        return 0 <= r && r < H && 0 <= c && c < W;
    };
    for (auto [r,c] : starts) {
        if (!inside(r,c) || grid[r][c] != '.' || dist[r][c] != -1) continue;
        dist[r][c] = 0;
        Q.push({r,c});
    }
    const int dr[] = {-1,1,0,0}, dc[] = {0,0,-1,1};
    while (!Q.empty()) {
        auto [r,c] = Q.front(); Q.pop();
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (!inside(nr,nc) || grid[nr][nc] != '.' || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            Q.push({nr,nc});
        }
    }
    return dist;
}

int main() {
    // int N; cin >> N;

    // string S; cin >> S;
}
