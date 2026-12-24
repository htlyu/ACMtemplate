void run(int mode) {
    int n = mode == 0 ? 60000 : mode == 1 ? 180000 : 100000;
    int m = mode == 0 ? 175000 : mode == 1 ? 420000 : 350000;
    vector<array<int, 3>> e(m);
    for (int i = 1; i <= m; ++i) {
        int u = i < n ? i : rng() % n + 1;
        int v = i < n ? i + 1 : rng() % n + 1;
        int w = mode == 2 ? i < n ? i % 3 : abs(u - v) * 3 + 1
                          : rng() % (mode ? 1000000000 : 128);
        if (rng() & 1) swap(u, v);
        e[i - 1] = {u, v, w};
    }
    vector<pair<int, int>> queries(2 * m);
    for (auto& [id, w] : queries)
        id = rng() % m + 1, w = rng() % 4 ? (int)(rng() % 1000000) : graph_inf;
    watch.start();
    ReplacementPaths p(n, e, 1, n);
    watch.split();
    for (auto [id, w] : queries) consume(p.query(id, w));
}
