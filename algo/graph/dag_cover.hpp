#ifndef ACM_GRAPH_MATCHING
#define ACM_GRAPH_MATCHING
struct BipartiteMatching {
    int size = 0;
    vector<int> left, right;
    BipartiteMatching(int n, int m, const vector<array<int, 2>>& edges)
        : left(n + 1), right(m + 1) {
        vector<int> b(n + 2), rows;
        for (auto [u, v] : edges) {
            if (!b[u]++) rows.push_back(u);
            if (!left[u] && !right[v]) left[u] = v, right[v] = u, ++size;
        }
        int bound = min<int>(m, rows.size());
        if (size == bound) return;
        partial_sum(b.begin(), b.end(), b.begin());
        vector<int> a(edges.size()), q, d(n + 1);
        for (auto [u, v] : edges) a[--b[u]] = v;
        while (size < bound) {
            q.clear();
            d[0] = 0;
            for (int u : rows)
                if ((d[u] = left[u] ? 0 : -1)) q.push_back(u);
            for (int j = 0; j < ssize(q) && !d[0]; ++j) {
                int u = q[j];
                for (int i = b[u]; i < b[u + 1]; ++i)
                    if (int w = right[a[i]]; !d[w]) d[w] = d[u] - 1, q.push_back(w);
            }
            if (!d[0]) break;
            // 负层号首次入栈时改作非负游标。0 号左点代表任意空闲右点。
            for (int s : rows)
                if (!left[s]) {
                    q.assign(1, s);
                    while (!q.empty()) {
                        int u = q.back(), &i = d[u];
                        if (i < 0) i = b[u];
                        if (i == b[u + 1])
                            q.pop_back();
                        else if (int v = a[i++]; d[right[v]] == -ssize(q) - 1) {
                            if (right[v])
                                q.push_back(right[v]);
                            else {
                                ++size;
                                for (int x : q | views::reverse)
                                    right[v] = x, swap(left[x], v);
                                q.clear();
                            }
                        }
                    }
                }
        }
    }
};
#endif

#ifndef ACM_GRAPH_DAG_COVER
#define ACM_GRAPH_DAG_COVER
inline vector<vector<int>> path_cover(int n, const vector<array<int, 2>>& edges) {
    BipartiteMatching f(n, n, edges);
    vector<vector<int>> paths;
    paths.reserve(n - f.size);
    for (int i = 1; i <= n; ++i)
        if (!f.right[i]) {
            auto& path = paths.emplace_back();
            for (int u = i; u; u = f.left[u]) path.push_back(u);
        }
    return paths;
}
#endif
