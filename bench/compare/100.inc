void run(int mode) {
    int n = mode == 0 ? 42000 : mode == 1 ? 180000 : 8000;
    Dinic f(n);
    if (!mode) {
        for (int i = 2; i < n; ++i) {
            int w = rng() % 100 + 1;
            f.add_edge(1, i, w);
            f.add_edge(i, n, w);
        }
        for (int i = 0; i < 126000; ++i) {
            int u = 2 + rng() % (n - 2), v = 2 + rng() % (n - 2);
            f.add_edge(u, v, rng() % 100 + 1);
        }
    } else if (mode == 1) {
        for (int i = 1; i < n; ++i) f.add_edge(i, i + 1, 1);
        for (int i = 2; i <= n; ++i) f.add_edge(i, 1 + rng() % (i - 1), 1);
    } else {
        for (int i = 4; i < n; ++i) f.add_edge(i, i - 2, 1);
        for (int i = 0; i < 1600; ++i) f.add_edge(n - 1 - i, 2 + rng() % 15, 0);
    }
    f.max_flow(1, n);
    watch.start();
    auto a = cut_edges(f, 1, n);
    watch.stop();
    assert(ssize(a) == f.edge_count() + 1);
    for (int i = 1; i <= f.edge_count(); ++i) {
        auto [possible, required] = a[i];
        assert(!required || possible);
        if (mode == 2) {
            auto [u, v, c, x] = f.edge(i);
            assert(!required && possible == (!c && ((u ^ v) & 1)));
        }
        consume(possible);
        consume(required);
    }
}
