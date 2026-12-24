void run(int mode) {
    int n = mode == 0   ? 80000
            : mode == 1 ? 200000
                        : 250000,
        m = mode == 0   ? 220000
            : mode == 1 ? 400000
                        : 2 * n - 1,
        q = mode ? 250000 : 100000;
    vector<array<int, 3>> edges;
    auto weight = [&]() -> int { return mode == 1 ? rng() % 64 : 1 + rng() % 1000000; };
    for (int i = 1; i < n; ++i) edges.push_back({i, i + 1, mode == 2 ? i : weight()});
    while (ssize(edges) < m) {
        int u = 1 + rng() % n, v = 1 + rng() % n;
        if (mode == 2) u = v = ssize(edges) - n + 2;
        edges.push_back({u, v, mode == 2 ? n + u : weight()});
    }
    shuffle(edges.begin(), edges.end(), rng);
    vector<array<int, 3>> ask(q);
    for (auto& [u, v, x] : ask) {
        u = 1 + rng() % n;
        v = 1 + rng() % n;
        x = mode == 2 ? rng() % n : weight();
    }
    watch.start();
    KruskalTree t(n, move(edges), mode == 1);
    watch.split();
    for (auto [u, v, x] : ask) {
        int p = t.component(u, x, x & 1), a = t.lca(u, v);
        consume(p ? t.h.out[p] - t.h.in[p] + 1 : 0);
        consume(p && t.h.is_ancestor(p, v));
        consume(a ? t.weight[a] : 0);
    }
}
