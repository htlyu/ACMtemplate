void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 280000 : 300000, q = 2 * n;
    vector<array<int, 3>> e;
    auto add = [&](int u, int v) {
        if (rng() & 1) swap(u, v);
        int w = rng() % 23 ? rng() % 1000000001 : LLONG_MAX;
        e.push_back({u, v, w});
    };
    for (int i = 2; i <= n;) {
        int p = mode == 0 ? rng() % (i - 1) + 1 : i - 1;
        int j = mode == 0   ? min(n, i + int64_t(rng() % 5))
                : mode == 1 ? min(n, i + 1)
                            : n;
        add(p, i);
        for (int k = i; k < j; ++k) add(k, k + 1);
        if (mode || rng() % 4) add(j, p);
        i = j + 1;
    }
    if (mode != 2) shuffle(e.begin(), e.end(), rng);
    vector<pair<int, int>> queries(q);
    for (auto& [u, v] : queries) u = rng() % n + 1, v = rng() % n + 1;
    watch.start();
    Cactus c(n, e);
    watch.split();
    for (auto [u, v] : queries) consume(c.distance(u, v));
    watch.stop();
}
