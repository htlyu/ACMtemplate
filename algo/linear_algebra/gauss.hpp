#ifndef ACM_LINEAR_ALGEBRA_SOLUTION
#define ACM_LINEAR_ALGEBRA_SOLUTION
// 无解时 x 为空。有解时给出令自由变量为零的一组解，x[0] 占位。
template <class T> struct LinearSolution {
    int rank;
    optional<vector<T>> x;
    bool unique() const { return x && rank == ssize(*x) - 1; }
};
#endif

#ifndef ACM_LINEAR_ALGEBRA_GAUSS
#define ACM_LINEAR_ALGEBRA_GAUSS
inline LinearSolution<long double> gauss(vector<vector<long double>> a, int n,
                                         long double eps = 1e-12L) {
    int m = ssize(a) - 1, r = 0;
    for (int i = 1; i <= m; ++i) {
        auto& b = a[i];
        long double v = 0;
        for (int j = 1; j <= n; ++j) v = max(v, abs(b[j]));
        if (v)
            for (int j = 1; j <= n + 1; ++j) b[j] /= v;
        b[0] = abs(b[n + 1]) * numeric_limits<long double>::epsilon();
    }
    for (int j = 1; j <= n && r < m; ++j) {
        int p = r + 1;
        for (int i = p + 1; i <= m; ++i)
            if (abs(a[i][j]) > abs(a[p][j])) p = i;
        if (abs(a[p][j]) <= eps) continue;
        swap(a[++r], a[p]);
        auto& u = a[r];
        for (int i = r + 1; i <= m; ++i)
            if (a[i][j]) {
                auto& b = a[i];
                long double t = b[j] / u[j];
                b[0] += abs(t) * u[0];
                for (int k = j + 1; k <= n + 1; ++k) b[k] -= t * u[k];
            }
        // 这一行的误差量级已传完，零号位改记主元列。
        u[0] = j;
    }
    long double err = 4 * (r + 1);
    for (int i = r + 1; i <= m; ++i)
        if (abs(a[i][n + 1]) > eps + err * a[i][0]) return {r, nullopt};
    vector<long double> x(n + 1);
    for (int i = r; i; --i) {
        auto& b = a[i];
        int j = b[0];
        for (int k = j + 1; k <= n; ++k) b[n + 1] -= b[k] * x[k];
        x[j] = b[n + 1] / b[j];
    }
    return {r, move(x)};
}
#endif
