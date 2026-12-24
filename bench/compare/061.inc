void run(int mode) {
    int n = mode == 0   ? 100000
            : mode == 1 ? 500000
                        : 524289,
        q = mode == 0 ? 500000 : 1000000;
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; ++i) {
        int p = mode == 2 ? i - 1 : 1 + rng() % (i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    vector<pair<int, int>> query(q);
    for (auto& [u, v] : query) {
        u = 1 + rng() % n;
        v = 1 + rng() % n;
    }
    query.front() = {1, n};
    query.back() = {n, n};
    watch.start();
#if BASELINE
    LcaRmq t{Hld(g)};
#else
    LcaRmq t(g);
#endif
    watch.split();
    for (auto [u, v] : query) consume(t.lca(u, v));
}
