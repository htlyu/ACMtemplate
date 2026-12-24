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
