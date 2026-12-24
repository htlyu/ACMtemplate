void run(int mode) {
    int n = mode == 0 ? 16000 : mode == 1 ? 38000 : 30000;
    int m = mode == 0 ? 48000 : mode == 1 ? 130000 : 150000;
    int q = mode == 0 ? 480000 : mode == 1 ? 1600000 : 1500000;
    vector<pair<int, int>> edges(m), queries(q);
    for (int i = 0; i < m; ++i) {
        auto& [u, v] = edges[i];
        if (mode == 2) {
            u = i % n + 1;
            v = (i + 1) % n + 1;
            if (i % 13 == 0) v = u;
        } else {
            u = rng() % n + 1;
            v = rng() % n + 1;
        }
    }
    for (auto& [l, r] : queries) {
        l = rng() % m + 1;
        r = rng() % m + 1;
        if (mode == 2) r = min<int>(m, l + rng() % 300);
        if (l > r) swap(l, r);
    }
    watch.start();
    RangeComponents g(n, edges);
    watch.split();
    for (auto [l, r] : queries) consume(g.count(l, r));
}
