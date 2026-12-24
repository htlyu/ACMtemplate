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

#ifndef ACM_DATA_STRUCTURE_ROLLBACK_MO
#define ACM_DATA_STRUCTURE_ROLLBACK_MO
inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo) {
    vector<decltype(init)> ans(q.size());
    if (q.empty()) return ans;
    auto [b, head, next] = mo_order(n, ssize(q), [&](int i) { return q[i]; }, true);
    int mid = -1;
    for (int p : head) {
        mid += b;
        int r = mid;
        auto best = init;
        for (int i = p; i >= 0; i = next[i]) {
            auto [x, y] = q[i];
            while (r < y) best = add(++r, best);
            auto cur = best;
            for (int j = min(y, mid); j >= x; --j) cur = add(j, cur);
            ans[i] = cur;
            for (int j = x; j <= min(y, mid); ++j) undo(j);
        }
        while (r > mid) undo(r--);
    }
    return ans;
}
#endif
