void run(int mode) {
    int n = mode == 0 ? 50000 : mode == 1 ? 200000 : LLONG_MAX;
    int q = mode == 0 ? 60000 : mode == 1 ? 120000 : 50000;
    vector<int> init(mode == 2 ? 0 : n + 1);
    for (auto& x : init) x = (int)(rng() % 1000001) - 500000;
    vector<array<int, 4>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [id, l, r, v] = ops[i];
        int prev = (i + 1) / 2;
        id = mode == 1 ? rng() % (prev + 1) : prev;
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (mode == 2) {
            if (i % 6 == 0) l = 1, r = n;
            if (i % 6 == 2) l = r = n;
            if (i % 6 == 4) r = l;
        }
        v = (int)(rng() % 2001) - 1000;
    }
    watch.start();
    auto t = mode == 2 ? PersistentRangeAdd(n) : PersistentRangeAdd(init);
    watch.split();
    for (int i = 0; i < q; ++i) {
        auto [id, l, r, v] = ops[i];
        if (i % 2)
            consume(t.sum(id, l, r));
        else
            consume(t.add(id, l, r, v));
    }
}
