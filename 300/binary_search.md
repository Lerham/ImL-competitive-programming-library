# めぐる式二分探索（答えで二分探索）

`binary_search.cpp` の Source 行を含めて、関数を main より前に貼り付けます。

## 番兵の決め方

| 求める値 | ng（偽側） | ok（真側） | 戻り値 |
|---|---|---|---|
| 条件を満たす最小の整数 | L-1 | R+1 | 最小の真。なければ R+1 |
| 条件を満たす最大の整数 | R+1 | L-1 | 最大の真。なければ L-1 |

探索対象は整数区間 [L,R]。ng から ok への向きで判定が偽から真に単調変化する必要があります。番兵は実際の判定関数で評価しません。
L-1、R+1 は long long で表現可能な値を使ってください。両番兵が同じ場合も判定せず ok を返します。

## 例：昇順配列の最初の x 以上の位置（0始まり）

```cpp
vector<int> a = {1, 3, 3, 5, 8};
long long x = 3;
long long i = meguru_binary_search(-1, (long long)a.size(),
    [&](long long j) { return a[j] >= x; });
// i == 1。a.size() が返ったら該当なし。
```

配列の探索だけなら標準の lower_bound / upper_bound の方が短く書けます。

## 例：条件を満たす最大の整数

```cpp
long long ans = meguru_binary_search(101, -1,
    [](long long x) { return x*x <= 40; });
// ans == 6（探索対象 0..100）
```

判定が O(T) なら全体 O(T log D)、追加空間 O(1)。D は番兵間の距離。中点計算は long long の範囲全体でもオーバーフローしませんが、判定の式や番兵を用意する際の演算は別途注意してください。
