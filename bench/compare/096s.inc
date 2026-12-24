void run(int mode) {
    int h = 2100, k = 3500;
    int l = mode == 0 ? h : 1, r = mode == 1 ? h : 1;
    int s = 1, t = l + k + r + 3, n = t;
    vector<array<int, 3>> e;
    for (int i = 1; i <= l; ++i) e.push_back({i, i + 1, LLONG_MAX});
    for (int i = 1; i <= r; ++i) e.push_back({n - i, n - i + 1, LLONG_MAX});
    for (int i = 0; i < k; ++i) {
        int x = l + i + 2;
        e.push_back({l + 1, x, mode == 2 ? LLONG_MAX : 1});
        e.push_back({x, n - r, 1});
        if (mode == 2)
            for (int j = 0; j < 20; ++j)
                e.push_back({x, l + 2 + (int)(rng() % k), rng() % 7 == 0 ? 0 : 3});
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
