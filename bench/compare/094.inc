void run(int mode) {
    int n = mode == 1 ? 450000 : 180000, m = mode == 1 ? 1200000 : 450000;
    vector<array<int, 2>> edges;
    if (mode == 2) edges = {{1, 2}, {2, 3}, {3, 1}};
    if (mode == 1)
        for (int i = 1; i < n; ++i) edges.push_back({i, i + 1});
    while (ssize(edges) < m) {
        int u = 1 + 2 * (rng() % (n / 2)), v = 2 + 2 * (rng() % (n / 2));
        if (rng() & 1) swap(u, v);
        edges.push_back({u, v});
    }
    watch.start();
    auto c = bipartite_coloring(n, edges);
    watch.stop();
    assert(bool(c) == (mode != 2));
    consume(bool(c));
    if (c) {
        for (int i = 1; i <= n; ++i) assert((*c)[i] == 1 || (*c)[i] == 2);
        for (auto [u, v] : edges) assert((*c)[u] != (*c)[v]);
        consume(*c);
    }
}
