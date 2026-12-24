template <int B> void neighbors(int mode) {
    int n = mode == 1 ? 500000 : 100000, m = n;
    vector<vector<int>> g(n + 1);
    vector<u64> a(n + 1);
    vector<tuple<int, int, u64>> op(m);
    for (int v = 1; v <= n; ++v) {
        a[v] = mode == 2 ? ~0ULL : 50000 + rng() % 50001;
        if (v > 1) {
            int p = mode == 2 ? 1 : rng() % (v - 1) + 1;
            g[p].push_back(v);
            g[v].push_back(p);
        }
    }
    for (int i = 0; i < m; ++i) {
        int kind = i % 3;
        int v = mode == 2 && kind != 1 ? 1 : rng() % n + 1;
        op[i] = {kind, v, mode == 2 ? rng() : 0ULL - rng() % 10};
    }
    watch.start();
    NeighborhoodXor<B> t(g, a);
    watch.split();
    for (auto [k, u, d] : op) {
        if (!k) t.increment_neighbors(u);
        if (k == 1) t.add(u, d);
        if (k == 2) consume(t.query(u));
    }
    for (int u = 1; u <= n; ++u) consume(t.value(u));
}
void run(int mode) {
    if (mode == 2)
        neighbors<64>(mode);
    else
        neighbors<20>(mode);
}
