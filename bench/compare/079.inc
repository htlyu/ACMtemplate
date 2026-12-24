void run(int mode) {
    int n = mode == 0 ? 90 : mode == 1 ? 112 : 135;
    int m = mode == 0 ? 500 : mode == 1 ? 6400 : 900;
    int k = mode == 0 ? 8191 : mode == 1 ? 32767 : 1000000007;
    vector<array<int, 3>> e;
    for (int i = 1; i < n; ++i) e.push_back({i, i + 1, (int)(rng() % 100000)});
    while (ssize(e) < m) {
        int u = rng() % n + 1, v = rng() % n + 1, w = rng() % 100000;
        if (mode == 2) {
            if (u == v) continue;
            if (u > v) swap(u, v);
        }
        e.push_back({u, v, w});
    }
    watch.start();
    auto d = discount_paths(n, e, k);
    watch.stop();
    consume(d);
}
