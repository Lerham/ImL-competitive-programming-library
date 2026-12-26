// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/a301341391ed4790fc83b7a33b93db654affb711/400/BFS.cpp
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

int main() {
    // int N; cin >> N;

    // string S; cin >> S;
}
