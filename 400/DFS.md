# DFS（深さ優先探索）

既存の `dfs(pos, G, visited)` は到達可能な頂点を bool 配列で記録する。
`dfs(pos, i)` は既存のグローバル G・visited を使い、DFS木での深度+初期値を `dfs_depth` に保存する。

```cpp
// グローバル G に1-indexedの隣接リストを作成後
fill(visited.begin(), visited.end(), false);
fill(dfs_depth.begin(), dfs_depth.end(), 0);
dfs(1, 1);
int d = dfs_depth[v]; // 未訪問は0、始点1、DFS木の深度+1
```

- 初期値 i >= 1。固定配列の範囲内（0..200008、通常は1-indexed）だけを頂点番号に使う。
- 訪問済みと深度の保存先は区別し、2引数版で訪問した頂点のみ深度が有効。
- 値は訪問の通し番号でも、一般グラフの最短距離でもない。
- 既に visited が true の頂点には再帰しない。再探索前に両配列をリセットする。
- 再帰が深い場合はスタックオーバーフローに注意。反復版は [UndirectedGraph.cpp](UndirectedGraph.cpp) を参照。
- 既存コードをコピーする際は同名のグローバル変数を重複宣言しない。

## 反復DFSで木構造・探索順を取得する

既存の再帰版とは独立した関数。グローバルの G, visited, dfs_depth を更新せず、ステータスを戻り値にまとめる。

```cpp
vector<vector<int>> graph(n+1);
graph[u].push_back(v); // 有向辺 u -> v
auto res = dfs_result(n, graph, 1);
auto all = dfs_forest(n, graph); // 未到達の頂点も順に新しい根として探索
```

前提: n>=0、頂点番号・隣接先は 1..n、graph.size() >= n+1。単始点は n>=1、start は 1..n。n=0 の森は頂点情報が添字0のみ、順序配列は空。
無向グラフでは両方向に辺を登録する。複数根指定は `dfs_result_from_roots(n, graph, roots)`（roots の要素は 1..n、重複や探索済みの根は飛ばす。空なら未到達のまま）。

| フィールド | 意味 |
|---|---|
| parent[v] | DFS木の親。根・未到達なら -1 |
| depth[v] | DFS木の深さ（根0、未到達 -1）。一般グラフの最短距離とは異なる |
| tin[v] | preorder の添字（0始まり）。未到達 -1 |
| tout[v] | DFS木の部分木を表す半開区間の右端。未到達 -1 |
| order | 頂点に初めて入った順序（preorder） |
| postorder | 頂点から出た順序 |
| subtree_size[v] | DFS木の子孫＋自分の数、未到達なら0 |

`order[tin[v]..tout[v])` が v のDFS木上の部分木、`tout[v]-tin[v]` が部分木サイズ。
到達済み頂点 u が v の祖先（v 自身を含む）である条件は `tin[u] <= tin[v] && tin[v] < tout[u]`。
退出時刻に独立した時計は置かないため、祖先と最後の子で tout が一致することもある。

有向非巡回グラフ（DAG）なら、`dfs_forest` の postorder を逆転すると全頂点のトポロジカル順になる。
`dfs_result` では始点から到達できた部分グラフだけの順序。閉路検出はこの関数では行わない。

時間 O(n+m)、追加空間 O(n)（複数根版では根の候補数も含める）。再帰を使わないので深いパスでも再帰スタックを消費しない。
