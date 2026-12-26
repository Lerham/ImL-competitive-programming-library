# BFS（幅優先探索）

重みなし有向・無向グラフの始点から各頂点までの最短距離（辺数）を求める。到達不能は `-1`。計算量は O(N+M)。

## 基本版

[BFS.cpp](BFS.cpp) の関数をコンテスト用の `main` の前にコピーする。

```cpp
Graph G(N + 1);
G[u].push_back(v);  // 無向なら G[v].push_back(u) も追加
auto dist = dist_bfs(N, G);     // 始点1
auto dist2 = dist_bfs(N, G, 2); // 始点2
```

## 色による辺の制限

```cpp
vector<vector<pair<int, int>>> G(N + 1);
G[u].push_back({v, color});     // {行き先, 色}
G[v].push_back({u, color});     // 無向の場合

vector<int> allowed(9, 0);      // 色1..8を使う場合
allowed[1] = 1;                // 色1の辺だけ通れる
auto dist = dist_bfs(N, G, 1, allowed);
```

同じ色の辺は何度でも利用できる。購入する色集合を全探索する場合でも、隣接リストの構築は一度でよい。

## 前提

- N >= 1、頂点は 1..N、G.size() >= N+1。
- 始点と各辺の行き先は必ず 1..N。
- 色付き辺の色は allowed の有効な添字（0..allowed.size()-1）。
- 辺の重さは1。重みが異なる場合は [Dijkstra](Graph/Dijkstra/README.md) 等を検討。
- 親や経路復元も必要なら [UndirectedGraph.cpp](UndirectedGraph.cpp) の BFSResult を参照。

## 管理

コードの正本はこのGitHubリポジトリ。更新・利用は最新のBFS.cppを参照し、他のメモへコードを二重管理しない。
