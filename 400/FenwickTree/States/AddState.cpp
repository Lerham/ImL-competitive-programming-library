// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/FenwickTree/States/AddState.cpp
// Usage: FenwickTree<AddState<long long>> fw(a);
template <class Value>
struct AddState {
    using T = Value;
    static constexpr bool supports_lower_bound = true;

    static T e() { return T(0); }
    static T op(T a, T b) { return a + b; }
    static T inv(T a) { return -a; }
};
