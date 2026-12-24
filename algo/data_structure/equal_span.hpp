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

#ifndef ACM_DATA_STRUCTURE_RANKS
#define ACM_DATA_STRUCTURE_RANKS
struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};
#endif

#ifndef ACM_DATA_STRUCTURE_EQUAL_SPAN
#define ACM_DATA_STRUCTURE_EQUAL_SPAN
inline vector<int> equal_span(const vector<int>& a, const vector<pair<int, int>>& q) {
    auto id = Ranks(a).id;
    vector<pair<int, int>> span(a.size());
    auto add = [&](int i, int best) {
        auto& [l, r] = span[id[i]];
        l = r ? l : i;
        r = max(r, i);
        return max(best, r - min(l, i));
    };
    // 撤销临时段时，最先加入的同色点最后删除。永久段整段清空。
    auto undo = [&](int i) {
        auto& r = span[id[i]].second;
        r = r == i ? 0 : r;
    };
    return rollback_mo(ssize(a) - 1, q, 0LL, add, undo);
}
#endif
