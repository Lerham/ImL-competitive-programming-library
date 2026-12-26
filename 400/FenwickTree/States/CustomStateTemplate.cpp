// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/FenwickTree/States/CustomStateTemplate.cpp
// Edit only this struct for a custom commutative group.
// Example: bitwise OR cannot be used because it has no inverse,
// so range queries [l, r) are impossible with an ordinary Fenwick Tree.
struct CustomFenwickState {
    using T = long long;
    static constexpr bool supports_lower_bound = false;

    static T e() { return 0; }
    static T op(T a, T b) {
        // TODO: replace with a commutative associative operation.
        return a + b;
    }
    static T inv(T a) {
        // TODO: return the inverse of a for op().
        return -a;
    }
};
