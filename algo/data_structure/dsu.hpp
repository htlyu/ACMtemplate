#ifndef ACM_DATA_STRUCTURE_DSU
#define ACM_DATA_STRUCTURE_DSU
struct Dsu {
    // 根存负的集合大小，非根存父节点。
    vector<int> p;
    explicit Dsu(int n) : p(n + 1, -1) {}

    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    int size(int x) { return -p[find(x)]; }
    bool same(int u, int v) { return find(u) == find(v); }
    bool unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return false;
        if (p[u] > p[v]) swap(u, v);
        p[u] += p[v];
        p[v] = u;
        return true;
    }
};
#endif
