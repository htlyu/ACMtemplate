#ifndef ACM_MISC_MERGE_INTERVALS
#define ACM_MISC_MERGE_INTERVALS
inline vector<pair<int, int>> merge_intervals(vector<pair<int, int>> a) {
    // 先把相邻且相交的闭区间反复合并，剩下的相邻两段必不相交。
    int k = 0;
    for (auto [l, r] : a) {
        while (k && a[k - 1].second >= l && a[k - 1].first <= r) {
            auto [x, y] = a[--k];
            l = min(l, x), r = max(r, y);
        }
        a[k++] = {l, r};
    }
    a.resize(k);
    if (ranges::is_sorted(a)) return a;
    if (ranges::is_sorted(a | views::reverse)) {
        ranges::reverse(a);
        return a;
    }
    ranges::sort(a, {}, [](auto p) { return p.first; });
    return merge_intervals(move(a));
}
#endif
