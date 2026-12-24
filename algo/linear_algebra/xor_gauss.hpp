#ifndef ACM_LINEAR_ALGEBRA_SOLUTION
#define ACM_LINEAR_ALGEBRA_SOLUTION
// 无解时 x 为空。有解时给出令自由变量为零的一组解，x[0] 占位。
template <class T> struct LinearSolution {
    int rank;
    optional<vector<T>> x;
    bool unique() const { return x && rank == ssize(*x) - 1; }
};
#endif

#ifndef ACM_LINEAR_ALGEBRA_XOR_GAUSS
#define ACM_LINEAR_ALGEBRA_XOR_GAUSS
template <class Row> LinearSolution<bool> xor_gauss(vector<Row> a, int n) {
    int m = ssize(a) - 1, r = 0;
    vector<int> p(n + 1);
    bool ok = true;
    for (int i = 1; i <= m; ++i) {
        assert(ssize(a[i]) > n);
        int j = 0;
        while (true) {
            if constexpr (requires { a[i]._Find_next(j); })
                j = a[i]._Find_next(j);
            else
                j = a[i].find_next(j);
            if (j > n || !p[j]) break;
            a[i] ^= a[p[j]];
        }
        if (j <= n)
            p[j] = i, ++r;
        else if (a[i][0])
            ok = false;
    }
    if (!ok) return {r, nullopt};
    vector<bool> x(n + 1);
    if (r) {
        // 常数在 0 位。与已知解位做内积，恰好给出待解主元。
        auto y = a[1];
        y.reset().set(0);
        for (int j = n; j; --j)
            if (p[j]) {
                x[j] = (a[p[j]] & y).count() & 1;
                y.set(j, x[j]);
            }
    }
    return {r, move(x)};
}
#endif
