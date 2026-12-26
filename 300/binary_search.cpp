// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/4a7aab829b765af3cbedd3fbbf64571e626c503f/300/binary_search.cpp
// めぐる式二分探索。ng 側は false、ok 側は true の番兵。
// ng から ok への方向に条件が false → true と単調に変化することが前提。
// 番兵そのものに pred を呼ばない。内部に true がなければ初期 ok を返す。
// ng == ok の場合は判定なしで ok を返す。詳しくは binary_search.md。
template<class Pred>
long long meguru_binary_search(long long ng, long long ok, Pred pred) {
    while ((ng < ok && ng + 1 < ok) || (ok < ng && ok + 1 < ng)) {
        // 同符号なら差、異符号なら和を使うことで符号付き整数のオーバーフローを防ぐ。
        long long mid = (ng < 0) != (ok < 0)
            ? (ng + ok) / 2
            : ng + (ok - ng) / 2;
        if (pred(mid)) ok = mid;
        else ng = mid;
    }
    return ok;
}
