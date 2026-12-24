void run(int mode) {
    int n = mode == 0 ? 7800 : mode == 1 ? 23000 : 37000;
    vector<int> w(n + 1);
    vector<array<int, 3>> edges;
    for (int i = 1; i <= n; ++i) {
        w[i] = mode == 2 ? (i == 1   ? 100
                            : i == n ? -101
                                     : 0)
                         : int64_t(rng() % 201) - 100;
        if (mode == 2) {
            if (i < n) edges.push_back({i, i + 1, 99});
        } else
            for (int j = 0; j < 5; ++j)
                edges.push_back({i, 1 + int64_t(rng() % n),
                                 mode ? int64_t(rng() % 4) : int64_t(rng() % 100)});
    }
    watch.start();
#if BASELINE
    int s = n + 1, t = n + 2;
    Dinic f(t);
    for (int i = 1; i <= n; ++i) {
        if (w[i] > 0) f.add_edge(s, i, w[i]);
        if (w[i] < 0) f.add_edge(i, t, -w[i]);
    }
    for (auto [u, v, c] : edges) f.add_edge(u, v, c);
    watch.split();
    f.max_flow(s, t);
    auto side = f.min_cut(s);
    side.resize(n + 1);
#else
    ProfitCut f(n, edges.size());
    for (int i = 1; i <= n; ++i) f.x[i] = w[i];
    for (auto [u, v, c] : edges) f.add(u, v, c);
    watch.split();
    auto side = f.cut();
#endif
    watch.stop();
    int value = 0;
    for (int i = 1; i <= n; ++i) value += w[i] * side[i];
    for (auto [u, v, c] : edges)
        if (side[u] && !side[v]) value -= c;
    assert(value >= 0 && (mode != 2 || value == 1));
    consume(value);
    consume(side);
}
