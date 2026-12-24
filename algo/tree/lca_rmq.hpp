#ifndef ACM_TREE_LCA_RMQ
#define ACM_TREE_LCA_RMQ
struct LcaRmq {
    vector<unsigned> in, label, mask, up;
    static unsigned low(unsigned x) { return x & -x; }

    explicit LcaRmq(const vector<vector<int>>& g = {}, int root = 1) {
        int n = ssize(g) - 1;
        if (n <= 0) return;
        assert(1 <= root && root <= n);
        if (n > INT32_MAX) throw length_error("LcaRmq");
        in.resize(n + 1);
        mask.resize(n + 1);
        up.resize(n + 1);
        // 左边存 DFS 序，右边作栈，mask 暂存父亲。
        up[n] = root;
        for (int i = 1, k = n; i <= n; ++i) {
            int u = up[k++];
            up[i] = u;
            in[u] = i;
            for (int v : g[u])
                if (v != mask[u]) {
                    mask[v] = u;
                    up[--k] = v;
                }
        }
        build();
    }
    explicit LcaRmq(const auto& h)
        : in(h.in.begin(), h.in.end()), mask(h.parent.begin(), h.parent.end()),
          up(h.rev.begin(), h.rev.end()) {
        if (h.n > INT32_MAX) throw length_error("LcaRmq");
        build();
    }
    void build() {
        label = in;
        for (int u : views::reverse(up)) {
            int p = mask[u];
            if (p && low(label[p]) < low(label[u])) label[p] = label[u];
        }
        // 逆序号表改存所在同标链的链顶之父。
        for (auto& x : up) {
            int u = x, p = mask[u];
            mask[u] = mask[p] | low(label[u]);
            x = label[u] == label[p] ? up[in[p]] : p;
        }
    }
    int lca(int u, int v) const {
        unsigned d = bit_floor((label[u] ^ label[v]) | 1u);
        unsigned h = low(mask[u] & mask[v] & -d);
        auto lift = [&](unsigned x) {
            unsigned k = bit_floor(mask[x] & (h - 1));
            return k ? up[(label[x] & -k) | k] : x;
        };
        u = lift(u);
        v = lift(v);
        return in[u] < in[v] ? u : v;
    }
};
#endif
