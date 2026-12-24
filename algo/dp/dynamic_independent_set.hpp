#ifndef ACM_DP_DYNAMIC_INDEPENDENT_SET
#define ACM_DP_DYNAMIC_INDEPENDENT_SET
struct DynamicIndependentSet {
    struct Mat {
        int a = 0, b = 0, c = LLONG_MIN, d = 0;
        int gain() const { return b - d; }
        bool operator==(const Mat&) const = default;
    };
    struct Node {
        int32_t l = 0, r = 0, p = 0;
        int w = 0, x = 0;
        Mat f;
    };
    vector<Node> t;
    i128 ans = 0;
    // 链内只看扣除轻儿子增益后的权值。矩阵第 2 列是允许和禁止链首的答案。
    void pull(int u) {
        auto& z = t[u];
        auto [a, b, c, d] = t[z.l].f;
        auto [e, f, g, h] = t[z.r].f;
        int x = max(0LL, z.x), p = max(b, a + x), q = max(d, c + x);
        z.f = {max(b + e, p + g), max(b + f, p + h), max(d + e, q + g),
               max(d + f, q + h)};
    }
    DynamicIndependentSet(const vector<vector<int>>& g, const vector<int>& w)
        : t(g.size()) {
        if (g.size() <= 1) return;
        vector<int32_t> q(g.size());
        int end = 1;
        q[0] = 1;
        for (int i = 0; i < end; i++) {
            int u = q[i];
            t[u].w = t[u].x = max(0LL, w[u]);
            for (int v : g[u])
                if (v != t[u].p) t[v].p = u, q[end++] = v;
        }
        // 建链前 l 是当前最大儿子，r 是子树大小。按轻子树权重平分。
        auto build = [&](auto&& self, int l, int r, int p) -> int {
            if (l == r) return 0;
            int h = ((int)t[q[l]].r + t[q[r]].r) / 2;
            int m = partition_point(q.begin() + l + 1, q.begin() + r,
                                    [&](int v) { return t[v].r > h; }) -
                    q.begin() - 1;
            int u = q[m];
            auto& z = t[u];
            z.p = p;
            z.l = self(self, l, m, u);
            z.r = self(self, m + 1, r, u);
            pull(u);
            return u;
        };
        while (end) {
            auto u = q[--end];
            int p = t[u].p;
            ++t[u].r;
            if (p) {
                t[p].r += t[u].r;
                if (t[u].r > t[t[p].l].r) swap(u, t[p].l);
            }
            if (!u) continue;
            // 已弹出的后缀正好容纳落选重儿子的整条链。末尾另留 0。
            int j = end;
            for (; u; u = t[u].l) q[j++] = u;
            q[j] = 0;
            auto f = t[build(build, end, j, -p)].f;
            ans += f.b;
            t[p].x -= f.gain();
        }
    }
    void set(int u, int w) {
        w = max(0LL, w);
        t[u].x += w - exchange(t[u].w, w);
        while (u) {
            auto& z = t[u];
            auto old = z.f;
            pull(u);
            if (old == z.f) break;
            // 负父标记一条轻边，跨链只需传播链首增益的差。
            if (z.p <= 0) {
                ans += z.f.b - old.b;
                if (old.gain() == z.f.gain()) break;
                t[-z.p].x += old.gain() - z.f.gain();
            }
            u = abs(z.p);
        }
    }
    int best() const { return ans; }
};
#endif
