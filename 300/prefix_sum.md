# 累積和

`A` は0-indexedの vector<long long>。関数を `main` の前にコピーする。

```cpp
vector<long long> A = {2, 5, 7};
auto S = prefix_sum(A);          // {0,2,7,14}
long long x = range_sum(S, 1, 3); // A[1]+A[2] = 12
```

入力が1-indexedの閉区間 [L,R] なら、`S[R]-S[L-1]` または `range_sum(S,L-1,R)`。
前処理 O(N)、区間和 O(1)。空区間は0。累積和と差が long long に収まること。S.size()=A.size()+1。
