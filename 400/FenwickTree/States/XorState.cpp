// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/main/400/FenwickTree/States/XorState.cpp
// Usage: FenwickTree<XorState<unsigned long long>> fw(a);
template <class Value>
struct XorState {
    using T = Value;
    static constexpr bool supports_lower_bound = false;

    static T e() { return T(0); }
    static T op(T a, T b) { return a ^ b; }
    static T inv(T a) { return a; }
};
