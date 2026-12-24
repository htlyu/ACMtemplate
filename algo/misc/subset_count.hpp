#ifndef ACM_MISC_SUBSET_COUNT
#define ACM_MISC_SUBSET_COUNT
inline int count_subsets_leq(const vector<int>& a, int limit) {
    int n = max<int>(0, ssize(a) - 1);
    assert(n < 63);
    i128 lo = i128(limit) + 1, hi = -i128(limit), prev = 0;
    vector<i128> v;
    for (auto w : a | views::drop(1)) {
        i128 x = abs((i128)w);
        (w < 0 ? lo : hi) += x;
        if (x) v.push_back(x);
    }
    i128 t = min(lo, hi);
    ranges::sort(v);
    int m = v.size();
    vector<i128> h{t};
    for (int i = 0; i < 4 && !v.empty(); i++) {
        for (int j = h.size(); j--;) h.push_back(h[j] - v.back());
        v.pop_back();
    }
    // 正权同和子集构成反链，方案数至多 C(62,31) < 2^59。
    constexpr int mask = (1LL << 59) - 1;
    vector<i128> b{1}, c{1};
    i128 cap = t * (1LL << 59);
    for (auto x : v) {
        if (x >= t) break;
        if (exchange(prev, x) != x && b.size() > c.size()) b.swap(c);
        x <<= 59;
        int i = b.size(), j = ranges::lower_bound(b, cap - x) - b.begin(), k = i + j;
        b.resize(k);
        while (j) {
            auto y = b[--j] + x;
            while (b[i - 1] > (y | mask)) b[--k] = b[--i];
            if ((b[i - 1] ^ y) <= mask) y += b[--i] & mask;
            b[--k] = y;
        }
        b.erase(b.begin() + i, b.begin() + k);
    }
    int ans = 0;
    for (auto r : h) {
        int j = 0, sum = 0;
        cap = r * (1LL << 59);
        for (auto x : b | views::reverse) {
            while (j < ssize(c) && c[j] < cap - x) sum += c[j++] & mask;
            ans += sum * (x & mask);
        }
    }
    ans <<= n - m;
    return lo <= hi ? ans : (1LL << n) - ans;
}
#endif
