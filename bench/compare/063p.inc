void run(int mode) {
    int n = mode == 0 ? 80000 : 200000,
        m = mode == 0   ? 220000
            : mode == 1 ? 400000
                        : n - 1,
        q = mode ? 200000 : 100000;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= m; ++i) {
        int u = i < n ? i : 1 + rng() % n, v = i < n ? i + 1 : 1 + rng() % n;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> w(n + 1);
    iota(w.begin(), w.end(), 0LL);
    if (mode == 1)
        for (int& x : w) x = rng() % 64;
    else if (!mode)
        shuffle(w.begin() + 1, w.end(), rng);
    vector<array<int, 3>> ask(q);
    for (auto& [u, v, x] : ask) {
        u = 1 + rng() % n;
        v = 1 + rng() % n;
        x = mode == 1 ? rng() % 64 : rng() % n;
    }
    watch.start();
    KruskalTree t(g, w, mode == 1);
    watch.split();
    for (auto [u, v, x] : ask) {
        int p = t.component(u, x, x & 1), a = t.lca(u, v);
        consume(p ? t.h.out[p] - t.h.in[p] + 1 : 0);
        consume(p && t.h.is_ancestor(p, v));
        consume(a ? t.weight[a] : 0);
    }
}
