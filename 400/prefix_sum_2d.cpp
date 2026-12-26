// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/5f98951ac611faa849d210a2ba1435cbc9ab155d/400/prefix_sum_2d.cpp
#include <bits/stdc++.h>
using namespace std;

// A は長方形、0-indexed。S[r][c] は [0,r)×[0,c) の和。O(HW)。
vector<vector<long long>> prefix_sum_2d(const vector<vector<long long>>& A) {
    int H = (int)A.size(), W = H == 0 ? 0 : (int)A[0].size();
    vector<vector<long long>> S(H + 1, vector<long long>(W + 1, 0));
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            S[r+1][c+1] = A[r][c] + S[r][c+1] + S[r+1][c] - S[r][c];
        }
    }
    return S;
}

// 0-indexed、半開長方形 [r1,r2)×[c1,c2)。O(1)。
long long rectangle_sum(const vector<vector<long long>>& S,
                        int r1, int c1, int r2, int c2) {
    return S[r2][c2] - S[r1][c2] - S[r2][c1] + S[r1][c1];
}
