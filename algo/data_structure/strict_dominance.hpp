#ifndef ACM_DATA_STRUCTURE_RADIX_SORT
#define ACM_DATA_STRUCTURE_RADIX_SORT
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}
#endif

#ifndef ACM_DATA_STRUCTURE_STRICT_DOMINANCE
#define ACM_DATA_STRUCTURE_STRICT_DOMINANCE
struct DominanceRow {
    vector<u64> w;
    shared_ptr<vector<int>> rank;
    bool operator[](int j) const {
        int k = (*rank)[j];
        return k / 64 < ssize(w) && (w[k / 64] >> (k % 64) & 1);
    }
};
// full 为真时 w 保留原编号的完整位集。
inline vector<DominanceRow> strict_dominance(const vector<vector<int>>& a,
                                             bool full = false) {
    int n = max<int>(0, ssize(a) - 1);
    auto rank = make_shared<vector<int>>(n + 1);
    vector<DominanceRow> ans(n + 1, {{}, rank});
    auto& id = *rank;
    vector<int> end(n + 1, n);
    // 压缩布局只记首维严格小于的个数，到第二维才按需分配。
    int first = 1 + (!full && n && ssize(a[1]) > 2);
    vector<pair<int, int>> p(n), tmp;
    for (int d = 1; n && d < ssize(a[1]); ++d) {
        for (int i = 1; i <= n; ++i) p[i - 1] = {a[i][d], i};
        radix_sort(p, tmp);
        bool live = false;
        vector<u64> seen(n / 64 + 1);
        int j = 0, t = 1, lo = n + 1;
        for (auto [v, i] : p) {
            while (p[j].first < v) {
                int h = id[p[j++].second];
                lo = min(lo, h);
                seen[h / 64] |= 1ULL << (h % 64);
            }
            auto& w = ans[i].w;
            if (d == 1) {
                id[i] = full ? i : t++;
                if (!full) end[i] = j;
                if (d < first) continue;
            }
            if (d == first) {
                int k = end[i];
                if (k >= lo) {
                    w.assign(seen.begin(), seen.begin() + k / 64 + 1);
                    w.back() &= ~0ULL >> (63 - k % 64);
                }
            } else {
                for (int k = 0; k < ssize(w); ++k) w[k] &= seen[k];
                while (!w.empty() && !w.back()) w.pop_back();
            }
            live |= !w.empty();
        }
        if (!live && (d >= first || !j)) break;
    }
    if (full)
        for (auto& row : ans) row.w.resize(n / 64 + 1);
    return ans;
}
#endif
