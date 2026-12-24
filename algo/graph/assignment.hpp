#ifndef ACM_GRAPH_ASSIGNMENT
#define ACM_GRAPH_ASSIGNMENT
struct Assignment {
    i128 weight;
    vector<int> right;
};
inline optional<Assignment> maximum_assignment(const vector<vector<optional<int>>>& w) {
    int n = max<int>(0, ssize(w) - 1);
    constexpr i128 inf = i128(1) << 120;
    vector<int> m(n + 1), p(n + 1), id(n + 1);
    vector<i128> b(n + 1, LLONG_MIN), d(n + 1);

    iota(id.begin(), id.end(), 0LL);
    // 列最大值是初始可行势。列势只增，未插入行的所有约化费用均非负。
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (w[i][j]) b[j] = max(b[j], i128(*w[i][j]));
    i128 ans = accumulate(b.begin() + 1, b.end(), i128(0));
    for (int i = 1; i <= n; ++i) {
        m[0] = i;
        int y = 0, k = n, h = n + 1 - i;
        i128 z;
        // id 前 h 个是空列，末尾是已定列。相同距离优先通往空列。
        while (true) {
            int x = m[y], at = 0;
            // 非虚列的匹配边紧，用列势和匹配权反推行势。
            i128 a = y ? d[y] + *w[x][y] - b[y] : 0;
            z = inf;
            for (int t = 1; t <= k; ++t) {
                int j = id[t];
                i128 r = w[x][j] ? a + b[j] - *w[x][j] : inf;
                if (!y || r < d[j]) d[j] = r, p[j] = y;
                if (d[j] < z) {
                    z = d[j];
                    at = t;
                    // 只有空列能直接结束增广，否则同距列仍须全部松弛。
                    if (t <= h && z == d[y]) break;
                }
            }
            if (!at) return nullopt;
            y = id[at];
            swap(id[at], id[at <= h ? h : k--]);
            if (!m[y]) break;
        }
        ans -= z;
        for (int t = k + 1; t <= n; ++t) {
            int j = id[t];
            b[j] += z - d[j];
        }
        while (y) m[y] = m[p[y]], y = p[y];
    }
    m[0] = 0;
    return Assignment{ans, move(m)};
}
#endif
