void run(int mode) {
    int n = mode == 1 ? 300000 : 100000;
    int m = mode == 1 ? 600000 : 350000;
    WeightedGraph g(n + 1);
    auto add = [&](int u, int v, int w, int i) {
        g[u].push_back({v, w, i});
        g[v].push_back({u, w, i});
    };
    for (int i = 1; i <= m; ++i) {
        if (mode == 2) {
            if (i < n)
                add(i, i + 1, i % 64 == 0 ? 1 : 0, i);
            else
                add(1, n, LLONG_MAX - i, i);
        } else {
            int u = i < n ? i : rng() % n + 1;
            int v = i < n ? i + 1 : rng() % n + 1;
            int w = rng() % (mode ? 1000000000 : 100);
            add(u, v, w, i);
        }
    }
    watch.start();
#if BASELINE
    auto d = dijkstra(g, 1).dist;
#else
    auto d = distances(g, 1);
#endif
    watch.stop();
    consume(d);
}
