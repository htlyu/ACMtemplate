#ifndef ACM_DATA_STRUCTURE_ROLLBACK_DSU
#define ACM_DATA_STRUCTURE_ROLLBACK_DSU
struct RollbackDsu {
    vector<int> p;
    vector<pair<int, int>> st;
    int pairs; // 含自身的连通无序点对数。

    RollbackDsu(int n) : p(n + 1, -1), pairs(n) { st.reserve(n); }
    int find(int x) const { return p[x] < 0 ? x : find(p[x]); }
    int size(int x) const { return -p[find(x)]; }
    bool same(int x, int y) const { return find(x) == find(y); }
    int snapshot() const { return st.size(); }
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (p[x] > p[y]) swap(x, y);
        pairs += p[x] * p[y];
        p[x] += p[y];
        st.emplace_back(y, exchange(p[y], x));
        return true;
    }
    void rollback(int t) {
        while (snapshot() > t) {
            auto [y, z] = st.back();
            st.pop_back();
            int x = exchange(p[y], z);
            p[x] -= z;
            pairs -= p[x] * z;
        }
    }
};
#endif

#ifndef ACM_DATA_STRUCTURE_OFFLINE_CONNECTIVITY
#define ACM_DATA_STRUCTURE_OFFLINE_CONNECTIVITY
struct OfflineConnectivity {
    int n, times;
    vector<array<int, 4>> edges;

    OfflineConnectivity(int n, int t) : n(n), times(t) {}
    void add(int l, int r, int x, int y) {
        if (l <= r) edges.push_back({l, r, x, y});
    }
    void run(auto visit) const {
        if (!times) return;
        RollbackDsu d(n);
        auto e = edges;
        auto dfs = [&](auto&& self, int l, int r, int m) -> void {
            int s = d.snapshot(), k = 0;
            for (int i = 0; i < m; ++i) {
                auto [a, b, x, y] = e[i];
                if (a <= l && r <= b)
                    d.unite(x, y);
                else if (a <= r && l <= b)
                    swap(e[i], e[k++]);
            }
            // 两个子区间都只需这 k 条部分覆盖边。子调用仅重排前缀。
            if (k && d.snapshot() + 1 < n) {
                int mid = midpoint(l, r);
                self(self, l, mid, k);
                self(self, mid + 1, r, k);
            } else {
                for (int i = l - 1; i < r;) visit(++i, as_const(d));
            }
            d.rollback(s);
        };
        dfs(dfs, 1, times, e.size());
    }
};
#endif
