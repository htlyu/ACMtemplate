void run(int mode) {
    int k = mode == 0   ? 160
            : mode == 1 ? 256
                        : 1600,
        h = mode == 2 ? 1 : k, n = k + h + 1;
    vector<int> w(n + 1);
    vector<array<int, 3>> edges;
    w[1] = k * h;
    for (int j = 1; j <= h; j++) w[k + 1 + j] = -k;
    for (int i = 1; i <= k; i++) {
        edges.push_back({i, i + 1, k * h});
        for (int j = 1; j <= h; j++) edges.push_back({i + 1, k + 1 + j, 1});
    }
    if (mode == 1) {
        for (auto& x : w) x = -x;
        for (auto& [u, v, c] : edges) swap(u, v);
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
    assert(value == 0 && ranges::none_of(side, identity{}));
    consume(value);
    consume(side);
}
