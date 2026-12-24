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
