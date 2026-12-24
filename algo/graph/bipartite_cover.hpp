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

#ifndef ACM_GRAPH_BIPARTITE_COVER
#define ACM_GRAPH_BIPARTITE_COVER
struct BipartiteCover {
    int size;
    vector<char> left, right, required_left, required_right;
    BipartiteCover(int n, int m, const vector<array<int, 2>>& e)
        : right(m + 1), required_left(n + 1), required_right(m + 1) {
        BipartiteMatching f(n, m, e);
        size = f.size;
        vector<int> next;
        auto mark = [&](int side, auto& mate, auto& rev, auto& req) {
            vector<int> q;
            for (int i = 1; i < ssize(mate); ++i)
                if (mate[i])
                    req[i] = 1;
                else
                    q.push_back(i);
            if (q.empty()) return;
            vector<int> h(mate.size(), -1);
            next.resize(e.size());
            for (int i = 0; i < ssize(e); ++i) next[i] = exchange(h[e[i][side]], i);
            for (int j = 0; j < ssize(q); ++j)
                for (int i = h[q[j]]; i >= 0; i = next[i]) {
                    int v = rev[e[i][!side]];
                    if (req[v]) req[v] = 0, q.push_back(v);
                }
        };
        mark(0, f.left, f.right, required_left);
        mark(1, f.right, f.left, required_right);
        left = required_left;
        for (int v = 1; v <= m; ++v) right[v] = f.right[v] && !left[f.right[v]];
    }
};
#endif
