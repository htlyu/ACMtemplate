void run(int mode) {
    int n = mode == 0 ? 330 : mode == 1 ? 490 : 560;
    vector<array<int, 3>> e;
    vector<int> p(n + 1);
    if (mode != 1)
        for (int& x : p) x = (int)(rng() % 10000000);
    auto edge = [&](int u, int v, int w) { e.push_back({u, v, w + p[v] - p[u]}); };
    for (int i = 1; i < n; ++i)
        edge(i, i + 1, mode == 2 ? LLONG_MAX / n - 10000000 : rng() % 10000);
    if (mode == 1) {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) edge(i, j, rng() % 100000000);
    } else if (!mode) {
        edge(n, 1, 0);
        for (int i = 0; i < n * 4; ++i) {
            int u = rng() % n + 1, v = rng() % n + 1, w = rng() % 100000;
            edge(u, v, w);
        }
    }
    watch.start();
#if BASELINE
    auto d = Floyd(n, e).dist;
#else
    auto d = floyd(n, e);
#endif
    watch.stop();
    consume(d);
}
