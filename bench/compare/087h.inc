void run(int mode) {
    int n = mode == 0 ? 195000 : mode == 1 ? 250000 : 196001, q = 4 * n;
    vector<array<int, 3>> e;
    auto add = [&](int u, int v) {
        if (rng() & 1) swap(u, v);
        int w = rng() % 5 ? LLONG_MAX - rng() % 1000 : 0;
        e.push_back({u, v, w});
    };
    if (mode == 0) {
        int h = n / 3;
        for (int i = 1; i <= h; ++i) add(i, i + h);
        add(h, 1);
        for (int i = h; i > 1; --i) add(i - 1, i);
        for (int i = 1; i <= h; ++i) add(i, i + 2 * h);
    } else if (mode == 1) {
        for (int i = 2; i <= n; ++i) {
            if (i % 37) add(i, i / 2);
            if (i % 11 == 1) add(i, i);
        }
    } else {
        for (int i = 2; i < n; i += 2) {
            if (i % 4) {
                add(1, i);
                add(1, i + 1);
                add(i, i + 1);
            } else {
                add(1, i);
                add(i, 1);
                add(i + 1, i);
            }
        }
    }
    if (mode) shuffle(e.begin(), e.end(), rng);
    vector<pair<int, int>> queries(q);
    for (auto& [u, v] : queries) {
        u = rng() % n + 1;
        v = rng() % n + 1;
        if (mode == 2 && u != 1 && rng() % 3) v = u ^ 1;
    }
    watch.start();
    Cactus c(n, e);
    watch.split();
    for (auto [u, v] : queries) consume(c.distance(u, v));
    watch.stop();
}
