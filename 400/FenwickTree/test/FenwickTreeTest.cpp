// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/FenwickTree/test/FenwickTreeTest.cpp
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;

#include "../FenwickTree.cpp"
#include "../States/AddState.cpp"
#include "../States/XorState.cpp"
#include "../States/MulState.cpp"

using ll = long long;
using mint = modint998244353;

void test_add() {
    // A[1..5] = {2, 1, 3, 4, 5}
    FenwickTree<AddState<ll>> fw(vector<ll>{0, 2, 1, 3, 4, 5});

    assert(fw.size() == 5);
    assert(fw.prefix(0) == 0);
    assert(fw.prefix(3) == 6);
    assert(fw.prod(2, 4) == 8);  // 1 + 3 + 4

    fw.apply(2, 10);             // A[2] += 10
    assert(fw.get(2) == 11);
    assert(fw.prod(1, 3) == 16); // 2 + 11 + 3

    fw.set(4, -2);               // A[4] = -2
    assert(fw.get(4) == -2);
    assert(fw.prod(3, 5) == 6);  // 3 - 2 + 5
}

void test_add_lower_bound() {
    // Every element is non-negative, as required by lower_bound.
    FenwickTree<AddState<ll>> fw(vector<ll>{0, 2, 3, 5});

    assert(fw.lower_bound(1) == 1);
    assert(fw.lower_bound(2) == 1);
    assert(fw.lower_bound(3) == 2);
    assert(fw.lower_bound(5) == 2);
    assert(fw.lower_bound(6) == 3);
    assert(fw.lower_bound(10) == 3);
    assert(fw.lower_bound(11) == 4);  // N + 1 means "not found".
}

void test_xor() {
    FenwickTree<XorState<unsigned long long>> fw(vector<unsigned long long>{0, 1, 2, 3, 4});

    assert(fw.prefix(3) == (1ULL ^ 2ULL ^ 3ULL));
    assert(fw.prod(2, 4) == (2ULL ^ 3ULL ^ 4ULL));

    fw.apply(2, 7);  // A[2] ^= 7
    assert(fw.get(2) == (2ULL ^ 7ULL));
    assert(fw.prod(1, 3) == (1ULL ^ (2ULL ^ 7ULL) ^ 3ULL));

    fw.set(4, 10);
    assert(fw.get(4) == 10ULL);
}

void test_mul() {
    FenwickTree<MulState<mint>> fw(vector<mint>{0, 2, 3, 5, 7});

    assert(fw.prod(1, 4).val() == 210);

    fw.apply(2, mint(11));  // A[2] *= 11
    assert(fw.get(2).val() == 33);
    assert(fw.prod(1, 3).val() == 330);

    fw.set(3, mint(13));
    assert(fw.get(3).val() == 13);
    assert(fw.prod(2, 4).val() == 3003);  // 33 * 13 * 7
}

int main() {
    test_add();
    test_add_lower_bound();
    test_xor();
    test_mul();

    cout << "FenwickTree tests passed\n";
}
