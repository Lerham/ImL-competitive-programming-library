// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/FenwickTree/starter/MulFenwickStarter.cpp
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using Graph = vector<vector<int>>;
using Matrix = vector<vector<long long>>;
const int inf = 1 << 30;
const ll INF = 1LL << 60;
const ld pi = acosl(-1.0L);
const ll mod = 998244353;
using mint = atcoder::modint998244353;

#define rep(i, n) for (ll i = 1; i <= n; i++)
#define reps(i, l, r) for (ll i = (l); i <= (r); i++)
#define rrep(i, n) for (ll i = (n); i >= 1; i--)

constexpr bool do_debug = true;
vector<string> debug_log;
#define debug(...) do {} while (false)
#define debug_mark(message) do {} while (false)
void print_debug_log() {
    if (!do_debug || debug_log.empty()) return;
    cout << "\n========== DEBUG ==========\n";
    for (const string& s : debug_log) cout << s << '\n';
    cout << "===========================\n";
}
void printyn(bool ok) { cout << (ok ? "Yes" : "No") << endl; }

ll N, M, Q, T;
vll A(500009);
string S;
int H, W;
vector<string> grid(300009);

// Point Multiply / Range Product. Indices are 1-indexed and prod(l, r) is [l, r].
// All values and multipliers must be non-zero.
struct MulState {
    using T = mint;
    static T e() { return 1; }
    static T op(T a, T b) { return a * b; }
    static T inv(T a) { return a.inv(); }
};

template <class State>
class FenwickTree {
   public:
    using T = typename State::T;

    int n;
    vector<T> bit;
    vector<T> values;

    FenwickTree(int n) : n(n), bit(n + 1, State::e()), values(n + 1, State::e()) {}
    FenwickTree(const vector<T>& a) : FenwickTree((int)a.size() - 1) {
        for (int i = 1; i <= n; i++) apply(i, a[i]);
    }

    // A[p] = op(A[p], delta)
    void apply(int p, T delta) {
        assert(1 <= p && p <= n);
        values[p] = State::op(values[p], delta);
        for (; p <= n; p += p & -p) bit[p] = State::op(bit[p], delta);
    }

    T get(int p) const {
        assert(1 <= p && p <= n);
        return values[p];
    }

    void set(int p, T value) {
        assert(1 <= p && p <= n);
        apply(p, State::op(State::inv(values[p]), value));
    }

    T prefix(int r) const {
        assert(0 <= r && r <= n);
        T result = State::e();
        for (; r > 0; r -= r & -r) result = State::op(result, bit[r]);
        return result;
    }

    T prod(int l, int r) const {
        assert(1 <= l && l <= r && r <= n);
        return State::op(prefix(r), State::inv(prefix(l - 1)));
    }
};

// Query 0 p x: A[p] *= x
// Query 1 l r: print product of A[l, r] modulo 998244353
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<mint> a(n + 1);
    for (int i = 1; i <= n; i++) {
        long long value;
        cin >> value;
        a[i] = value;
        assert(a[i].val() != 0);
    }

    FenwickTree<MulState> fw(a);
    while (q--) {
        int type;
        cin >> type;
        if (type == 0) {
            int p;
            long long value;
            cin >> p >> value;
            mint x = value;
            assert(x.val() != 0);
            fw.apply(p, x);
        } else {
            int l, r;
            cin >> l >> r;
            cout << fw.prod(l, r).val() << '\n';
        }
    }
    print_debug_log();
}
