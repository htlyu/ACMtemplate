void run(int mode) {
    int n = mode == 0 ? 330 : mode == 1 ? 490 : 560;
    vector<array<int, 3>> e;
    for (int i = 1; i < n; ++i)
        e.push_back({i, i + 1, mode == 2 ? LLONG_MAX / n : (int)(rng() % 10000)});
    if (mode == 1) {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j < i; ++j) e.push_back({i, j, (int)(rng() % 100000000)});
    } else if (mode == 0) {
        for (int i = 0; i < n * 4; ++i) {
            int u = rng() % n + 1, v = rng() % n + 1, w = rng() % 100000;
            e.push_back({u, v, w});
        }
    } else {
        for (int i = 1; i <= n; ++i) e.push_back({i, i, 0});
    }
    watch.start();
#if BASELINE
    Floyd f(n, e, true);
    watch.stop();
    consume(f.min_cycle);
    consume(f.dist);
#else
    auto [c, d] = min_cycle(n, e);
    watch.stop();
    consume(c);
    consume(d);
#endif
}
