void run(int mode) {
    int n = mode == 1 ? 52000 : mode == 2 ? 95001 : 22000;
    int m = mode == 1 ? 155000 : mode == 2 ? 195000 : 45000;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; ++i) {
        auto& [u, v] = edges[i];
        if (mode == 2) {
            u = i % n + 1;
            v = (i + 1) % n + 1;
            if (i & 1) swap(u, v);
        } else if (mode == 1 && i < n - 1) {
            u = 2 + i;
            v = rng() % (u - 1) + 1;
        } else {
            u = rng() % n + 1;
            v = rng() % n + 1;
        }
    }
    watch.start();
    RecentForest f(n, m);
    for (auto [x, y] : edges) consume(f.add(x, y));
}
