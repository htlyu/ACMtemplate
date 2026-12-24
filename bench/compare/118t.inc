void run(int mode) {
    int n = 120000, k = mode == 0 ? 15 : mode == 1 ? 63 : 127;
    vector<vector<int>> g(n + 1);
    vector<u64> a(n + 1);
    vector<pair<int, u64>> op(n * 2);
    for (int v = 1; v <= n; ++v) {
        a[v] = rng();
        if (v > 1) {
            int p = (v - 2) / k + 1;
            g[p].push_back(v);
            g[v].push_back(p);
        }
    }
    for (int i = 0; i < ssize(op); ++i) {
        int v = rng() % (n / k) + 1;
        op[i] = {v, rng()};
    }
    watch.start();
    NeighborhoodXor<64> t(g, a);
    watch.split();
    for (int i = 0; i < ssize(op); ++i) {
        auto [u, d] = op[i];
        if (i % 16 < 14)
            t.increment_neighbors(u);
        else if (i % 16 == 14)
            t.add(u, d);
        else
            consume(t.query(u));
    }
    for (int u = 1; u <= n; ++u) consume(t.value(u));
}
