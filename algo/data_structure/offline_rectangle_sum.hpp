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

#ifndef ACM_DATA_STRUCTURE_OFFLINE_RECTANGLE_SUM
#define ACM_DATA_STRUCTURE_OFFLINE_RECTANGLE_SUM
inline vector<i128> offline_rectangle_sum(const vector<array<int, 5>>& updates,
                                          const vector<array<int, 4>>& queries) {
    int m = updates.size(), n = m + queries.size();
    // 负编号表示左端之前。坐标相等时，查询左端、修改、查询右端依次出现。
    auto at = [&](int i, int d) {
        int k = abs(i);
        d += 2 * (i > 0);
        return k <= m ? updates[k - 1][d] : queries[k - m - 1][d];
    };
    vector<pair<int, int>> a, b;
    auto sweep = [&](int d) -> auto& {
        a.clear();
        a.reserve(2 * n);
        for (int i = -n; i <= n; ++i)
            if (i) a.emplace_back(at(i, d), i);
        radix_sort(a, b);
        return a;
    };
    vector<int> pos(2 * n + 1);
    int h = 0;
    bool last = false;
    for (auto [y, j] : sweep(1)) {
        bool add = abs(j) <= m;
        if (add && !last) ++h;
        pos[n + j] = h;
        last = add;
    }
    h -= last; // 连续修改共用一槽，最后一个查询之后的修改均无贡献。
    vector<array<u128, 4>> bit(h + 1);
    vector<i128> ans(queries.size());
    for (auto [x, i] : sweep(0)) {
        int k = abs(i);
        u128 X = u128(x) - (i < 0);
        for (int j : {-k, k}) {
            int t = pos[n + j];
            u128 Y = u128(at(j, 1)) - (j < 0);
            if (k <= m) {
                u128 v = updates[k - 1][4];
                if (i != j) v = -v;
                for (; t <= h; t += t & -t) {
                    auto& [s, sx, sy, sxy] = bit[t];
                    s += v;
                    sx += v * X;
                    sy += v * Y;
                    sxy += v * X * Y;
                }
            } else {
                int q = k - m - 1;
                array<u128, 4> total{};
                for (; t; t -= t & -t)
                    for (int w = 0; w < 4; w++) total[w] += bit[t][w];
                auto [s, sx, sy, sxy] = total;
                u128 z = (s * X - sx) * Y - sy * X + sxy;
                ans[q] += i == j ? z : -z;
            }
        }
    }
    return ans;
}
#endif
