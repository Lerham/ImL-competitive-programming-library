# 関数グラフ（固定始点の軌道）

各頂点の行き先がちょうど1つ決まる関数グラフについて、始点を固定して長い反復を高速に求める。

```cpp
std::vector<int> f = {3, 3, 0, 1};  // 0→3→1→3→…
auto o = make_orbit(f, 0);
int v = o.kth(100); // 1
```

| メンバ | 意味 |
|---|---|
| `path` | 再訪直前までの軌道（時刻0から）。例：{0, 3, 1} |
| `mu` | 周期の入口までの移動回数。例：1 |
| `d` | 周期の長さ。例：2 |
| `kth(k)` | f を始点に k 回作用させた頂点。k=0 は始点 |

頂点は 0..N-1、f の全要素と始点はこの範囲内、N>=1、k>=0（long long）。
前計算 O(N)、追加空間 O(N)、クエリ O(1)。
K番目の状態・箱（初期状態を1番目とする問題）なら `kth(K-1)`。
前置部があるので単純に k%d とはできない。

- [実装（orbit.cpp）](orbit.cpp)
- 始点がクエリごとに異なる場合は [ダブリング](../../Doubling.cpp) も参照。
- 例題：[ABC167 D](https://atcoder.jp/contests/abc167/tasks/abc167_d)、[ABC258 E](https://atcoder.jp/contests/abc258/tasks/abc258_e)。

## テスト

リポジトリのルートで実行：

```sh
g++ -std=c++17 -O2 -Wall -Wextra 400/Graph/FunctionalGraph/tests/orbit_test.cpp -o orbit_test
./orbit_test
```

自己ループ、純周期、前置部、非0始点、LLONG_MAX、N<=5 の全写像で検証。
