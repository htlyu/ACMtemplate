#ifndef ACM_TREE_HLD
#define ACM_TREE_HLD
struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};
#endif

#ifndef ACM_TREE_SUBTREE_MODES
#define ACM_TREE_SUBTREE_MODES
inline vector<i128> subtree_modes(const Hld& h, const vector<int>& color) {
    vector<int> id;
    vector<int> freq(h.n + 1);
    vector<i128> ans(h.n + 1);
    if (ranges::any_of(color, [&](int x) { return x < 0 || x > h.n; })) {
        id.resize(h.n + 1);
        // 借 ans 暂存每个桶的首个代表，只排序冲突项。
        int m = 0, mod = (h.n - 1) | 1;
        for (int u = 1; u <= h.n; ++u) {
            auto& p = ans[1 + (u64)color[u] % mod];
            if (!p) p = u;
            if (color[p] == color[u])
                id[u] = p;
            else
                freq[m++] = u;
        }
        auto a = freq | views::take(m);
        ranges::sort(a, {}, [&](int u) { return color[u]; });
        int p = 0;
        for (int u : a) {
            if (color[p] != color[u]) p = u;
            id[u] = p;
        }
    }
    const auto& a = id.empty() ? color : id;
    int base = h.n, best = base;
    i128 sum = 0;
    auto add = [&](int u) {
        int& f = freq[a[u]];
        f = max(f, base) + 1;
        if (f > best) best = f, sum = 0;
        if (f == best) sum += color[u];
    };
    for (int i = h.n; i; --i) {
        int u = h.rev[i];
        add(u);
        for (int j = i + h.size[h.heavy[u]] + 1; j <= h.out[u]; ++j) add(h.rev[j]);
        ans[u] = sum;
        // 新链从历史最大值开始计数，所有旧颜色都视为零次。
        if (u == h.top[u]) base = best;
    }
    return ans;
}
#endif
