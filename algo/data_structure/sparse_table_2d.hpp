#ifndef ACM_DATA_STRUCTURE_SPARSE_TABLE_2D
#define ACM_DATA_STRUCTURE_SPARSE_TABLE_2D
struct SparseTable2D {
    int m = 0;
    vector<vector<vector<int>>> st;

    SparseTable2D(const vector<vector<int>>& a) {
        int n = ssize(a) - 1;
        if (n < 1 || a[1].size() < 2) return;
        m = ssize(a[1]) - 1;
        if (n > INT32_MAX / m) throw length_error("SparseTable2D");
        for (int h = 1, i = 0; h <= n; h *= 4, ++i) {
            auto& row = st.emplace_back();
            for (int w = 1, j = 0; w <= m; w *= 4, ++j) {
                int r = n - h + 1, c = m - w + 1;
                auto& t = row.emplace_back(r * c);
                if (!i && !j) {
                    for (int x = 0; x < n; ++x)
                        copy_n(a[x + 1].begin() + 1, m, t.begin() + x * m);
                    continue;
                }
                auto& p = j ? row[j - 1] : st[i - 1][0];
                int d = j ? w / 4 : m * h / 4, stride = j ? m - w / 4 + 1 : m;
                for (int x = 0; x < r; ++x)
                    for (int y = 0; y < c; ++y) {
                        int k = x * stride + y;
                        t[x * c + y] = max({p[k], p[k + d], p[k + 2 * d], p[k + 3 * d]});
                    }
            }
        }
    }

    int query(int x1, int y1, int x2, int y2) const {
        int i = (bit_width((u64)(x2 - x1 + 1)) - 1) / 2, h = 1LL << (2 * i);
        int j = (bit_width((u64)(y2 - y1 + 1)) - 1) / 2, w = 1LL << (2 * j);
        int a = x1 - 1, b = x2 - h, l = y1 - 1, r = y2 - w;
        auto row = [&](int x) {
            auto p = st[i][j].data() + x * (m - w + 1);
            int ans = max(p[l], p[r]);
            return r - l <= w ? ans : max({ans, p[l + w], p[r - w]});
        };
        int ans = max(row(a), row(b));
        return b - a <= h ? ans : max({ans, row(a + h), row(b - h)});
    }
};
#endif
