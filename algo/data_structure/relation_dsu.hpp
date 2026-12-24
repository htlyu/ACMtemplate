#ifndef ACM_DATA_STRUCTURE_RELATION_DSU
#define ACM_DATA_STRUCTURE_RELATION_DSU
struct RelationDsu {
    int k;
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;
    RelationDsu(int n, int k) : k(k), t(n + 1) {}

    int sub(int x, int y) const { return x - y + (x < y ? k : 0); }
    pair<int, int> find(int x) {
        auto& [p, d] = t[x];
        if (p < 0) return {x, 0};
        auto [r, v] = find(p);
        return {p = r, d = sub(d, k - v)};
    }
    int relation(int x, int y) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        return a == b ? sub(u, v) : -1;
    }
    bool unite(int x, int y, int w) {
        assert(0 <= w && w < k);
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        w = sub(w, sub(u, v));
        if (a == b) return !w;
        if (t[a].p < t[b].p) swap(a, b), w = sub(0, w);
        t[b].p += t[a].p;
        t[a] = {b, w};
        return true;
    }
};
#endif
