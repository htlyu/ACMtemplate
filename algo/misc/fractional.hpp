#ifndef ACM_MISC_FRACTIONAL
#define ACM_MISC_FRACTIONAL
// 恰选 k 项，分母均为正。乘积分成带符号高部和低 63 位比较。
inline long double max_ratio(vector<pair<int, int>> a, int k) {
    assert(1 <= k && k <= ssize(a));
    for (auto [x, y] : a) assert(y > 0);
    auto mul = [](i128 x, i128 y) {
        i128 z = (x & LLONG_MAX) * y;
        return pair{(x >> 63) * y + (z >> 63), u64(z) & LLONG_MAX};
    };
    for (i128 p = 0, q = 0;;) {
        i128 u = 0, v = 0;
        for (int i = 0; i < k; i++) u += a[i].first, v += a[i].second;
        if ((p == u && q == v) || k == ssize(a)) return (long double)u / v;
        p = u, q = v;
        bool small = q <= LLONG_MAX && abs(p) <= LLONG_MAX;
        nth_element(a.begin(), a.begin() + k - 1, a.end(), [&](auto x, auto y) {
            i128 dx = i128(x.first) - y.first, dy = i128(x.second) - y.second;
            auto d = small ? q * dx <=> p * dy : mul(q, dx) <=> mul(p, dy);
            return d == 0 ? x.second < y.second : d > 0;
        });
    }
}
#endif
