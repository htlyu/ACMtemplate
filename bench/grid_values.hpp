#pragma once
// 仅作基准对照。同样只存有效起点，直接存 64 位数值。
struct GridValues {
    int n, m;
    vector<vector<vector<int>>> st;
    explicit GridValues(const vector<vector<int>>& a)
        : n(ssize(a) - 1), m(ssize(a[1]) - 1), st(bit_width(static_cast<u64>(n))) {
        for (int i = 0; (1LL << i) <= n; ++i) {
            int h = n - (1LL << i) + 1;
            for (int j = 0; (1LL << j) <= m; ++j) {
                int w = m - (1LL << j) + 1;
                auto& row = st[i].emplace_back(h * w);
                if (!i && !j) {
                    for (int x = 0; x < n; ++x)
                        copy_n(a[x + 1].begin() + 1, m, row.begin() + x * m);
                    continue;
                }
                const auto& p = j ? st[i][j - 1] : st[i - 1][0];
                int stride = j ? w + (1LL << (j - 1)) : m;
                int step = j ? 1LL << (j - 1) : m << (i - 1);
                for (int x = 0; x < h; ++x)
                    for (int y = 0; y < w; ++y) {
                        int k = x * stride + y;
                        row[x * w + y] = max(p[k], p[k + step]);
                    }
            }
        }
    }
    int query(int x1, int y1, int x2, int y2) const {
        int i = bit_width(static_cast<u64>(x2 - x1 + 1)) - 1;
        int j = bit_width(static_cast<u64>(y2 - y1 + 1)) - 1;
        int w = m - (1LL << j) + 1;
        auto at = [&](int x, int y) { return st[i][j][x * w + y]; };
        --x1, --y1;
        x2 -= 1LL << i, y2 -= 1LL << j;
        return max({at(x1, y1), at(x1, y2), at(x2, y1), at(x2, y2)});
    }
};
