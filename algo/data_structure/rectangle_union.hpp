#ifndef ACM_DATA_STRUCTURE_RECTANGLE_UNION
#define ACM_DATA_STRUCTURE_RECTANGLE_UNION
inline u128 rectangle_union_area(const vector<array<int, 4>>& rects) {
    vector<array<int, 3>> e;
    vector<pair<int, int>> y;
    e.reserve(2 * rects.size());
    y.reserve(2 * rects.size());
    for (auto [x, a, z, b] : rects) {
        if (x == z || a == b) continue;
        y.emplace_back(min(a, b), e.size());
        y.emplace_back(max(a, b), e.size() + 1);
        e.push_back({min(x, z)});
        e.push_back({max(x, z)});
    }
    if (e.empty()) return 0;
    ranges::sort(y, {}, &pair<int, int>::first);
    // y 排一次。进入事件写低、高，退出事件写高、低。
    int n = -1;
    for (auto [x, i] : y) {
        if (n < 0 || y[n].first != x) y[++n].first = x;
        e[i][1] = e[i ^ 1][2] = n;
    }
    ranges::sort(e, {}, [](auto& u) { return u[0]; });
    vector<pair<int, u64>> t(2 * n);
    auto pull = [&](int p) {
        if (!t[p].first) t[p].second = p < n ? t[2 * p].second + t[2 * p + 1].second : 0;
    };
    u128 ans = 0;
    u64 last = 0;
    for (auto [x, l, r] : e) {
        ans += (u128)(x - last) * t[1].second;
        last = x;
        int d = l < r ? 1 : -1;
        if (d < 0) swap(l, r);
        l += n;
        r += n;
        int h = 1;
        // 只标记完整块。被选中的 p 恰含 h 个连续叶子。
        auto tag = [&](int p) {
            if ((t[p].first += d) != 0)
                t[p].second = (u64)y[(p + 1) * h - n].first - y[p * h - n].first;
            else
                pull(p);
        };
        for (int a = l, b = r; a < b; a /= 2, b /= 2, h *= 2) {
            if (a & 1) tag(a++);
            if (b & 1) tag(--b);
        }
        for (int a = l / 2, b = (r - 1) / 2; b; a /= 2, b /= 2) {
            if (a && a != b) pull(a);
            pull(b);
        }
    }
    return ans;
}
#endif
