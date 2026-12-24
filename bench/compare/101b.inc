void run(int mode) {
    int q = mode == 2 ? 400 : 1424;
    int n = mode == 2 ? 112 : q + 3, s = 1, t = n;
    vector<array<int, 4>> e;
    if (mode == 2) {
        for (int i = 1; i < n; ++i)
            for (int j = 0; j < q; ++j) e.push_back({i, i + 1, 1, i % 5 - 2});
    } else {
        int h = n - 1;
        e.push_back(mode ? array<int, 4>{s, h, q, 3} : array<int, 4>{h, t, q, 3});
        for (int i = 2; i < h; ++i) {
            e.push_back({mode ? h : s, i, 1, i});
            e.push_back({i, mode ? t : h, 1, -i});
        }
    }
    watch.start();
    MinCostFlow<> f(n);
    for (auto [u, v, c, w] : e) f.add_edge(u, v, c, w);
    watch.split();
    auto a = f.send(s, t, q);
    watch.stop();
    assert(a && a->first == q);
    vector<int> b(n + 1);
    i128 total = 0;
    for (int i = 0; i < ssize(e); ++i) {
        auto [u, v, c, w] = e[i];
        int x = f.flow(i + 1);
        assert(0 <= x && x <= c);
        b[u] += x;
        b[v] -= x;
        total += i128(x) * w;
    }
    b[s] -= q;
    b[t] += q;
    for (int x : b) assert(!x);
    assert(a->second == total);
    consume(pair{q, total});
}
