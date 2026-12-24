void run(int mode) {
    int n = 55000, t = 100000;
    vector<array<int, 4>> e;
    int u = mode == 1 ? n - 1 : n;
    for (int i = 1; i < u; ++i) e.push_back({1, t, i, i + 1});
    for (int i = 0; i < 130000; ++i) {
        int l = 1 + rng() % t, r = 1 + rng() % t;
        if (l > r) swap(l, r);
        if (mode == 2) r = l;
        int x = 1 + rng() % n, y = 1 + rng() % n;
        e.push_back({l, r, x, y});
    }
    watch.start();
    OfflineConnectivity d(n, t);
    for (auto [a, b, x, y] : e) d.add(a, b, x, y);
    watch.split();
    d.run([&](int i, const RollbackDsu& ds) {
        consume(i);
        consume(ds.pairs);
        consume(ds.same(i % n + 1, n));
        consume(ds.size(i % n + 1));
    });
}