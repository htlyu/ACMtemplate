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

#ifndef ACM_DATA_STRUCTURE_SPANNING_WIDTH
#define ACM_DATA_STRUCTURE_SPANNING_WIDTH
inline optional<i128> minimum_spanning_width(int n, vector<array<int, 3>> e) {
    if (n <= 1) return 0;
    if (n > ssize(e) + 1) return {};
    // 每个点都要有非环边入树。窗口左端至多 L，右端至少 R。
    int L = LLONG_MAX, R = LLONG_MIN;
    {
        vector<array<int, 2>> u(n + 1, {LLONG_MIN, LLONG_MAX});
        for (auto [x, y, w] : e)
            if (x != y)
                for (int v : {x, y}) u[v][1] = min(u[v][1], w), u[v][0] = max(u[v][0], w);
        for (int i = 1; i <= n; ++i) L = min(L, u[i][0]), R = max(R, u[i][1]);
    }
    Dsu f(n);
    i128 ans = i128(1) << 64;
    auto clear = [&](auto a) {
        // 根会覆盖原表，但必有至少 n-1 项，整表清空。
        if (ssize(a) + 1 >= n) return void(ranges::fill(f.p, -1));
        for (auto [x, y, w] : a) f.p[x] = f.p[y] = -1;
    };
    auto solve = [&](auto&& self, span<array<int, 3>> g, int l, int r, int k,
                     bool root = false) -> void {
        if (i128(r) - l >= ans || !ans) return;
        while (ssize(g) >= k && i128(r) - g.front()[2] >= ans) g = g.subspan(1);
        while (ssize(g) >= k && i128(g.back()[2]) - l >= ans) g = g.first(g.size() - 1);
        decltype(e) t;
        // 必含的边先缩掉，仍需 k 次合并。只有根独占输入表。
        if (l <= r) {
            for (auto [x, y, w] : g)
                if (l <= w && w <= r && f.unite(x, y) && !--k) break;
            auto v = g;
            int h = 0;
            if (k) {
                if (!root) t.resize(g.size()), v = t;
                for (auto [x, y, w] : g)
                    if ((w < l || w > r) && (x = f.find(x)) != (y = f.find(y)))
                        v[h++] = {x, y, w};
            }
            clear(g);
            if (!k) return void(ans = i128(r) - l);
            g = v.first(h);
        }
        int m = ssize(g);
        if (m < k) return;
        auto key = [](auto& a) { return a[2]; };
        auto cost = [&](int a, int b) { return i128(max(r, g[b][2])) - min(l, g[a][2]); };
        int p = 0, d = 1;
        // 根先试最窄的连续 k 项。往后在可动端点较多的一侧切。
        if (root || k == 1) {
            if (k > 1 && !ranges::is_sorted(g, {}, key)) ranges::sort(g, {}, key);
            i128 best = cost(0, k - 1);
            for (int i = 1; i + k <= m; i++)
                if (auto x = cost(i, i + k - 1); x < best) best = x, p = i;
            if (k == 1) return void(ans = min(ans, best));
        } else {
            d = g[(m - 1) / 2][2] < l;
            p = d ? m / 4 : m - 1 - m / 4;
        }
        int q = p, z = k;
        for (; q >= 0 && q < m; q += d ? 1 : -1)
            if (f.unite(g[q][0], g[q][1]) && !--z) break;
        int a = d ? p : q, b = d ? q : p;
        clear(g);
        if (!z) ans = min(ans, cost(a, b));
        if (root && ans == cost(a, a + k - 1)) return;
        // 从 a 正扫到 b，或从 b 逆扫到 a。失败时 b=m 或 a=-1。
        if (a >= d) self(self, g.first(b), min(l, g[a][2]), r, k);
        if (b < m - !d) self(self, g.subspan(a + 1), l, max(r, g[b][2]), k);
    };
    solve(solve, e, L, R, n - 1, true);
    return ans >> 64 ? nullopt : optional{ans};
}
#endif
