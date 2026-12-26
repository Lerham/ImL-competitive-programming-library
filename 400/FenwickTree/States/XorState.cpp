// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/FenwickTree/States/XorState.cpp
// Usage: FenwickTree<XorState<unsigned long long>> fw(a);
template <class Value>
struct XorState {
    using T = Value;
    static constexpr bool supports_lower_bound = false;

    static T e() { return T(0); }
    static T op(T a, T b) { return a ^ b; }
    static T inv(T a) { return a; }
};
