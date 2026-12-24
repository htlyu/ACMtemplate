void run(int mode) {
    int n = mode == 1 ? 100000 : 50000, high = mode ? 1000000000 : n;
    vector<array<int, 5>> ops(n);
    for (int i = 0; i < n; ++i) {
        auto& [p, x, l, r, k] = ops[i];
        p = mode == 0 ? rng() % (i + 1) : i;
        x = mode == 2 ? high : 1 + rng() % high;
        l = 1 + rng() % high;
        r = 1 + rng() % high;
        if (l > r) swap(l, r);
        k = rng() % (i + 1);
    }
    watch.start();
    FrequencyForest<true> f(high);
    vector<int> roots(n + 1);
    for (int i = 0; i < n; ++i) {
        auto [p, x, l, r, k] = ops[i];
        int u = f.add(roots[p], x);
        if (i % 8 == 0) {
            auto [a, b] = f.split(u, l, r);
            consume(f.total(a));
            consume(f.mode(b));
            u = f.merge(a, b);
        }
        roots[i + 1] = u;
        consume(f.mode(u));
    }
    watch.split();
    for (auto [p, x, l, r, k] : ops) {
        consume(f.query(roots[k], l, r));
#if BASELINE
        consume(f.largest_mode(roots[k]));
#else
        consume(f.mode_key(roots[k]));
#endif
    }
}
