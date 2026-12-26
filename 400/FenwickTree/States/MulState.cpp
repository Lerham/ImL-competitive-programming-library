// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/FenwickTree/States/MulState.cpp
// Usage: FenwickTree<MulState<mint>> fw(a);
// Every value and every multiplier must be non-zero, because inv() is used.
template <class Value>
struct MulState {
    using T = Value;
    static constexpr bool supports_lower_bound = false;

    static T e() { return T(1); }
    static T op(T a, T b) { return a * b; }
    static T inv(T a) { return a.inv(); }
};
