void run(int mode) {
    int n = mode == 1 ? 250000 : 100000;
    int m = mode == 1 ? 1200000 : 400000;
    vector<array<int, 3>> edges(m);
    for (int i = 0; i < m; ++i) {
        int u = mode == 2 ? 1 : rng() % n + 1;
        int v = mode == 2 && i % 3 == 0 ? 1 : rng() % n + 1;
        edges[i] = {u, v, (int)rng()};
    }
    watch.start();
    auto g = weighted_graph(n, edges, mode != 2);
    watch.stop();
    for (const auto& row : g) {
        consume(row.size());
        for (auto [v, w, id] : row) {
            consume(v);
            consume(w);
            consume(id);
        }
    }
}
