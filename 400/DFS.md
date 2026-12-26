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
