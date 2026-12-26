// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/FenwickTree/FenwickTree.cpp
// State must define:
//   using T = ...;
//   static T e();
//   static T op(T a, T b);     // commutative associative operation
//   static T inv(T a);         // inverse for op
//   static constexpr bool supports_lower_bound;
//
// All indices are 1-indexed. prod(l, r) means [l, r].
// Fenwick Tree requires the operation to be a commutative group.
template <class State>
class FenwickTree {
   public:
    using T = typename State::T;

   private:
    int n_;
    vector<T> bit_;
    vector<T> values_;

   public:
    FenwickTree() : FenwickTree(0) {}

    explicit FenwickTree(int n) : n_(n), bit_(n + 1, State::e()), values_(n + 1, State::e()) {}

    // values is expected to be 1-indexed: values[1..N].
    explicit FenwickTree(const vector<T>& values) : FenwickTree((int)values.size() - 1) {
        for (int i = 1; i <= n_; i++) set(i, values[i]);
    }

    int size() const { return n_; }

    // a[p] = op(a[p], delta)
    void apply(int p, T delta) {
        assert(1 <= p && p <= n_);
        values_[p] = State::op(values_[p], delta);

        for (; p <= n_; p += p & -p) {
            bit_[p] = State::op(bit_[p], delta);
        }
    }

    // a[p] = value
    void set(int p, T value) {
        assert(1 <= p && p <= n_);
        T delta = State::op(State::inv(values_[p]), value);
        apply(p, delta);
    }

    T get(int p) const {
        assert(1 <= p && p <= n_);
        return values_[p];
    }

    // op(a[1], ..., a[r])
    T prefix(int r) const {
        assert(0 <= r && r <= n_);
        T result = State::e();

        for (; r > 0; r -= r & -r) {
            result = State::op(result, bit_[r]);
        }
        return result;
    }

    // op(a[l], ..., a[r])
    T prod(int l, int r) const {
        assert(1 <= l && l <= r && r <= n_);
        return State::op(prefix(r), State::inv(prefix(l - 1)));
    }

    // For AddState only, with every a[i] >= 0:
    // returns the minimum 1-indexed i with prefix(i) >= target.
    // returns n_ + 1 when no such index exists.
    int lower_bound(T target) const {
        static_assert(State::supports_lower_bound,
                      "lower_bound is only available for an additive Fenwick Tree");
        if (target <= State::e()) return 1;

        int index = 0;
        int step = 1;
        while ((step << 1) <= n_) step <<= 1;

        for (; step > 0; step >>= 1) {
            int next = index + step;
            if (next <= n_ && bit_[next] < target) {
                target -= bit_[next];
                index = next;
            }
        }
        return index + 1;
    }
};
