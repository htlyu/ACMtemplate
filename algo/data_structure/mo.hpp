#ifndef ACM_DATA_STRUCTURE_MO_ORDER
#define ACM_DATA_STRUCTURE_MO_ORDER
inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}
#endif

#ifndef ACM_DATA_STRUCTURE_MO
#define ACM_DATA_STRUCTURE_MO
inline vector<int> mo(int n, const vector<pair<int, int>>& q, auto add, auto del,
                      auto get) {
    auto [b, head, ans] = mo_order(n, ssize(q), [&](int i) { return q[i]; });
    int l = 1, r = 0;
    for (int i : head)
        while (i >= 0) {
            auto [x, y] = q[i];
            if (x > r || y < l) {
                while (l <= r) del(r--);
                l = x;
                r = x - 1;
            }
            while (l > x) add(--l);
            while (r < y) add(++r);
            while (l < x) del(l++);
            while (r > y) del(r--);
            i = exchange(ans[i], get(i));
        }
    return ans;
}
#endif
