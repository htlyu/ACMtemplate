void run(int mode) {
    int n = mode == 0 ? 50000 : mode == 1 ? 200000 : 65536;
    int t = mode == 2 ? 131071 : n;
    vector<array<int, 4>> a;
    if (mode == 2) {
        for (int k = 1; k < n; k *= 2)
            for (int i = 1; i <= n; i += k * 2) a.push_back({2, t - 1, i, i + k});
    } else {
        a.resize(mode ? n : 2 * n);
        for (auto& [l, r, x, y] : a) {
            l = 1 + rng() % t;
            r = mode ? 1 + rng() % t : min<int>(t, l + rng() % 1024);
            if (l > r) swap(l, r);
            x = 1 + rng() % n;
            y = 1 + rng() % n;
        }
    }
    watch.start();
    OfflineConnectivity d(n, t);
    for (auto [l, r, x, y] : a) d.add(l, r, x, y);
    watch.split();
    d.run([&](int i, const RollbackDsu& ds) {
        consume(i);
        consume(ds.pairs);
        consume(ds.same(i % n + 1, n));
        consume(ds.size(i % n + 1));
    });
}
