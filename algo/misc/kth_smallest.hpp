#ifndef ACM_MISC_KTH_SMALLEST
#define ACM_MISC_KTH_SMALLEST
inline optional<int> kth_smallest(vector<int>& a, int l, int r, int k) {
    if (l < 1 || l > r || r >= ssize(a) || k < 1 || k > r - l + 1) return nullopt;
    auto p = a.begin() + l, q = a.begin() + r + 1, m = p + (k - 1);
    for (int t = 0;; ++t) {
        int n = q - p, x;
        if (t < 3 && n >= 128) {
            int d = n / 128, s = n / d, j = (m - p) / d;
            for (int i = 0; i < s; i++) iter_swap(p + i, p + i * d + d / 2);
            sort(p, p + s);
            x = p[j + (j < s / 2 ? 4 : -4)];
        } else
            x = accumulate(p, q, i128(0)) / n;
        auto u = p;
        for (auto i = p; i != q; u += *u < x) iter_swap(i++, u);
        if (m < u)
            q = u;
        else if ((p = partition(u, q, [&](int z) { return z == x; })) > m)
            return x;
    }
}
#endif
