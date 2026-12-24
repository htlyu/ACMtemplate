#ifndef ACM_DATA_STRUCTURE_SLIDING_WINDOW
#define ACM_DATA_STRUCTURE_SLIDING_WINDOW
// 依次取与最后一个起点 n-k+1 模 k 同余的项，每个窗口恰含一项。
vector<int> window_extreme(const vector<int>& a, int k, bool minimum = true) {
    int n = ssize(a) - 1;
    if (k < 1 || k > n) return {0};
    vector<int> b(n - k + 2);
    auto best = [&](int x, int y) { return minimum ? min(x, y) : max(x, y); };

    for (int i = n % k + 1; i < ssize(b); i += k) {
        b[i] = a[i];
        for (int j = i - 1; j > max(0LL, i - k); --j) b[j] = best(a[j], b[j + 1]);
        for (int j = i + 1; j < i + k; ++j) {
            b[i] = best(b[i], a[j]);
            if (j >= k) b[j - k + 1] = best(b[j - k + 1], b[i]);
        }
    }
    return b;
}
#endif

#ifndef ACM_DATA_STRUCTURE_SLIDING_WINDOW_2D
#define ACM_DATA_STRUCTURE_SLIDING_WINDOW_2D
vector<vector<int>> window_extreme_2d(const vector<vector<int>>& a, int h, int w,
                                      bool minimum = true) {
    if (h < 1 || h >= ssize(a) || w < 1 || w >= ssize(a[1])) return {{0}};
    int n = ssize(a) - 1, t = n - h + 1;
    vector<vector<int>> b(t + 1);
    for (int i = 1; i <= t; ++i) b[i] = window_extreme(a[i], w, minimum);
    auto join = [&](int x, int y) {
        if (y > t) b[0] = window_extreme(a[y], w, minimum), y = 0;
        for (int j = 1; j < ssize(b[x]); ++j) {
            int& u = b[x][j];
            u = minimum ? min(u, b[y][j]) : max(u, b[y][j]);
        }
    };
    // 取与 t 模 h 同余的行，必须递增处理，保证后面的行仍是原值。
    for (int i = n % h + 1; i <= t; i += h) {
        for (int j = i - 1; j > max(0LL, i - h); --j) join(j, j + 1);
        for (int j = i + 1; j < i + h; ++j) {
            join(i, j);
            if (j >= h && j - h + 1 < i) join(j - h + 1, i);
        }
    }
    b[0].assign(b[1].size(), 0);
    return b;
}
#endif
