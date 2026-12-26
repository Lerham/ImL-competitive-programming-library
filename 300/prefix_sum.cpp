// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/5f98951ac611faa849d210a2ba1435cbc9ab155d/300/prefix_sum.cpp
#include <bits/stdc++.h>
using namespace std;

// A は 0-indexed。S[i] = A[0]+...+A[i-1]。O(N)。
vector<long long> prefix_sum(const vector<long long>& A) {
    vector<long long> S(A.size() + 1, 0);
    for (size_t i = 0; i < A.size(); ++i) S[i + 1] = S[i] + A[i];
    return S;
}

// 0-indexed の半開区間 [l,r)。0 <= l <= r <= N。O(1)。
long long range_sum(const vector<long long>& S, int l, int r) {
    return S[r] - S[l];
}
