#ifndef ACM_DATA_STRUCTURE_XOR_DSU
#define ACM_DATA_STRUCTURE_XOR_DSU
struct XorDsu {
    map<int, int> id;
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;

    pair<int, int> root(int i) {
        auto& [p, d] = t[i];
        if (p < 0) return {i, 0};
        auto [r, v] = root(p);
        return {p = r, d ^= v};
    }
    auto find(int x) {
        auto [it, fresh] = id.try_emplace(x, t.size());
        if (fresh) t.emplace_back();
        return root(it->second);
    }
    optional<int> difference(int x, int y) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        if (a != b) return nullopt;
        return u ^ v;
    }
    bool unite(int x, int y, int w) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        if (a == b) return (u ^ v) == w;
        if (t[a].p < t[b].p) swap(a, b);
        t[b].p += t[a].p;
        t[a] = {b, u ^ v ^ w};
        return true;
    }
};
#endif
