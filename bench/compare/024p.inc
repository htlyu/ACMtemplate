void run(int mode) {
    int n = mode == 1 ? 150000 : 50000, high = mode == 2 ? LLONG_MAX : n;
    vector<int> parent(n + 1), value(n + 1);
    vector<array<int, 3>> query(n);
    for (int i = 1; i <= n; ++i) {
        if (i > 1) parent[i] = mode == 2 ? i - 1 : 1 + rng() % (i - 1);
        value[i] = 1 + rng() % high;
        auto& [p, l, r] = query[i - 1];
        p = 1 + rng() % i;
        l = 1 + rng() % high;
        r = 1 + rng() % high;
        if (l > r) swap(l, r);
    }
    watch.start();
    FrequencyForest<true> f(high, false);
    vector<int> root(n + 1);
    for (int i = n; i >= 1; --i) {
        root[i] = f.add(root[i], value[i]);
        int p = parent[i];
        if (p) root[p] = f.merge(root[p], root[i]);
    }
    watch.split();
    for (auto [i, l, r] : query) {
        consume(f.query(root[i], l, r));
#if BASELINE
        consume(f.largest_mode(root[i]));
#else
        consume(f.mode_key(root[i]));
#endif
    }
}
