void run(int mode) {
    int n = mode == 0 ? 100003 : 295011;
    vector<int> a0(n), p(n + 1), sz(n + 1, 1), dep(n + 1);
    iota(a0.begin(), a0.end(), 1LL);
    if (mode == 1)
        ranges::reverse(a0);
    else
        shuffle(a0.begin(), a0.end(), rng);
    vector<u64> a(n + 1);
    for (int i = 1; i < n; ++i) {
        int u = a0[i], v = a0[mode == 0   ? rng() % i
                              : mode == 1 ? i - 1
                              : i < n / 2 ? i - 1
                                          : i - n / 2];
        p[u] = v;
        dep[u] = dep[v] + 1;
    }
    for (int i = n; i--;) {
        int u = a0[i];
        sz[p[u]] += sz[u];
        a[u] = mode ? 0ULL - dep[u] : rng();
    }
    watch.start();
#if BASELINE
    vector<vector<int>> g(n + 1);
    for (int u = 1; u <= n; ++u)
        if (p[u]) g[p[u]].push_back(u);
    auto ans = subtree_distance_xor<64>(Hld(g, a0[0]), a);
#else
    auto ans = subtree_distance_xor<64>(p, a);
#endif
    watch.stop();
    if (mode)
        for (int u = 1; u <= n; ++u) assert(ans[u] == (sz[u] % 2 ? a[u] : 0));
    else
        for (int i = 0; i < n; i += 2341) {
            int u = a0[i];
            u64 z = 0;
            for (int v = 1; v <= n; ++v) {
                int j = v;
                while (j && dep[j] > dep[u]) j = p[j];
                if (j == u) z ^= a[v] + dep[v] - dep[u];
            }
            assert(ans[u] == z);
        }
    consume(ans);
}