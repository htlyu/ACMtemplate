#ifndef ACM_GRAPH_MIN_PLUS_ROW
#define ACM_GRAPH_MIN_PLUS_ROW
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}
#endif

#ifndef ACM_GRAPH_MIN_PLUS
#define ACM_GRAPH_MIN_PLUS
inline vector<vector<int>> min_plus(const vector<vector<int>>& a,
                                    const vector<vector<int>>& b,
                                    vector<vector<int>> c = {}) {
    if (a.empty() || b.empty()) return {};
    if (c.empty()) c.assign(a.size(), vector<int>(b.back().size(), LLONG_MAX));

    for (int k = 1; k < ssize(b); ++k)
        if (!b[k].empty() && ranges::min(b[k]) != LLONG_MAX)
            for (int i = 1; i < ssize(a); ++i) min_plus_row(c[i], b[k], a[i][k]);
    return c;
}
#endif
