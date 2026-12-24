void run(int mode) {
    int n = mode == 1 ? 200000 : 120000;
    vector<vector<int>> g(n + 1);
    vector<u64> a(n + 1);
    vector<pair<int, u64>> op(n * 2);
    for (int v = 1; v <= n; ++v) {
        a[v] = rng();
        if (v > 1) {
            int p = mode == 2 ? v - 1 : mode == 1 ? 1 : (v - 2) / 15 + 1;
            g[p].push_back(v);
            g[v].push_back(p);
        }
    }
    for (int i = 0; i < ssize(op); ++i) {
        int v = mode == 1   ? (i % 4 ? 1 : rng() % n + 1)
                : mode == 2 ? rng() % n + 1
                            : rng() % (n / 15) + 1;
        op[i] = {v, rng()};
    }
    watch.start();
    NeighborhoodXor<32> t(g, a);
    watch.split();
    for (int i = 0; i < ssize(op); ++i) {
        auto [u, d] = op[i];
        if (i % 8 < 1)
            t.increment_neighbors(u);
        else if (i % 8 < 2)
            t.add(u, d);
        else
            consume(t.query(u));
    }
    for (int u = 1; u <= n; ++u) consume(t.value(u));
}
