void run(int mode) {
    int n = mode == 0 ? 128 : mode == 1 ? 1300 : 300000;
    int m = mode == 0 ? 85000 : mode == 1 ? 225000 : 95000;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; ++i) {
        auto& [u, v] = edges[i];
        u = rng() % n + 1;
        v = rng() % n + 1;
        if (mode == 0 && i % 4 == 0) u = 1;
        if (i % 19 == 0) v = u;
    }
    watch.start();
    RecentForest f(n, m);
    for (auto [x, y] : edges) consume(f.add(x, y));
}
