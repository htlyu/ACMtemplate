void run(int mode) {
    int n = 0, s = 1, t = 0;
    vector<array<int, 3>> e;
    auto add = [&](int u, int v, int w) { e.push_back({u, v, w}); };
    if (mode == 0) {
        int k = 24000;
        n = t = 2 * k + 2;
        for (int i = 1; i <= k; ++i) {
            add(s, i + 1, 1);
            add(k + 1 + i, t, 1);
            for (int j = 0; j < 8; ++j) add(i + 1, k + 2 + rng() % k, 1);
        }
    } else if (mode == 1) {
        int k = 1300, h = 12;
        n = t = k * h + 2;
        for (int i = 1; i <= k; ++i) {
            add(s, i + 1, 20 + rng() % 90);
            add(n - i, t, 20 + rng() % 90);
        }
        for (int i = 0; i < h - 1; ++i)
            for (int j = 0; j < k; ++j)
                for (int r = 0; r < 6; ++r) {
                    u64 capacity = rng();
                    u64 offset = rng();
                    add(2 + i * k + j, 2 + (i + 1) * k + offset % k, 5 + capacity % 24);
                }
    } else {
        int h = 1600, k = 3800;
        n = t = 2 * h + k + 2;
        for (int i = 1; i <= h; ++i) {
            add(i, i + 1, LLONG_MAX);
            add(n - i, n - i + 1, LLONG_MAX);
        }
        for (int j = 1; j <= k; ++j) {
            add(h + 1, h + 1 + j, 1);
            add(h + 1 + j, n - h, 1);
        }
    }
    watch.start();
    Dinic f(n);
    for (auto [u, v, c] : e) f.add_edge(u, v, c);
    watch.split();
    int sent = f.max_flow(s, t);
    auto from = f.min_cut(s), to = f.min_cut(t, true);
    watch.stop();
    vector<i128> b(n + 1);
    i128 cut = 0;
    for (int i = 0; i < ssize(e); ++i) {
        auto [u, v, c, x] = f.edge(i + 1);
        assert((array<int, 3>{u, v, c} == e[i]));
        assert(0 <= x && x <= c);
        b[u] += x;
        b[v] -= x;
        if (from[u] && !from[v]) cut += c;
    }
    b[s] -= sent;
    b[t] += sent;
    for (i128 x : b) assert(!x);
    assert(cut == sent);
    consume(sent);
    consume(from);
    consume(to);
}
