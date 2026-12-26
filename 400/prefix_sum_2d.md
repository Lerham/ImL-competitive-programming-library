# 二次元累積和

長方形の0-indexed配列 A を渡す。関数を `main` の前にコピーする。

```cpp
vector<vector<long long>> A = {{1,2,3},{4,5,6}};
auto S = prefix_sum_2d(A);
long long x = rectangle_sum(S,0,1,2,3); // 2+3+5+6=16
```

行 [r1,r2)、列 [c1,c2) を指定する。1-indexed閉区間 (R1,C1)〜(R2,C2) は `rectangle_sum(S,R1-1,C1-1,R2,C2)`。
0 <= r1 <= r2 <= H、0 <= c1 <= c2 <= W。
S の形は (H+1)×(W+1)。H=0 の空配列なら {{0}}、W=0 なら H+1 行×1 列。
各累積和と計算途中の値が long long に収まること。前処理 O(HW)、長方形和 O(1)、空範囲0。
