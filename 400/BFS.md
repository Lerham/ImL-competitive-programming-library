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

## 多始点BFS

`dist_bfs_multi(N, G, {1, 3})` で始点1または3からの最短距離を求める。
すべての始点を最初にキューへ入れる。始点は必ず 1..N。重複始点は一度だけ、空なら全頂点 `-1`。

## グリッドBFS

```cpp
vector<string> grid = {"...", ".#.", "..."};
auto d = dist_grid_bfs(grid, {{0, 0}, {2, 2}});
```

行・列は0-indexed、長方形、上下左右の `.` のマスのみ通行可。
始点1個なら `{{r,c}}`、壁・範囲外の始点は無視。複数始点からの最短距離を返す。
壁・到達不能は `-1`。戻り値は H×W。空の始点集合なら全要素 `-1`、H=0なら空、W=0ならH個の空行を返す。隣接リストを作らず、境界を確認してから格子を参照する。
計算量は O(HW + 始点数)。

## 前提

- N >= 1、頂点は 1..N、G.size() >= N+1。
- 始点と各辺の行き先は必ず 1..N。
- 色付き辺の色は allowed の有効な添字（0..allowed.size()-1）。
- 辺の重さは1。重みが異なる場合は [Dijkstra](Graph/Dijkstra/README.md) 等を検討。
- 親や経路復元も必要なら [UndirectedGraph.cpp](UndirectedGraph.cpp) の BFSResult を参照。

## 管理

コードの正本はこのGitHubリポジトリ。更新・利用は最新のBFS.cppを参照し、他のメモへコードを二重管理しない。
