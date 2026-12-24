void run(int mode) {
    int n = mode == 1 ? 810037 : 265721, q = 135000;
    vector<array<int, 4>> op(q);
    for (int i = 0; i < q; ++i) {
        auto& [k, l, r, v] = op[i];
        k = mode == 0 ? i % 4 : i % 8;
        l = 1 + rng() % n;
        r = min(l + (int)(rng() % 64), n);
        if (mode == 1) {
            r = 1 + rng() % n;
            if (l > r) swap(l, r);
        }
        if (mode == 2) {
            r = n;
            if (k == 1) l = 1;
            if (k >= 2) r = l;
        }
        v = k == 0 ? (int)(rng() % 10000000001ULL) - 5000000000LL
                   : (int)(rng() % 1000000000);
    }
    watch.start();
    HistoricalSum t(n);
    watch.split();
    for (auto [k, l, r, v] : op) {
        if (k == 0)
            t.add(l, r, v);
        else if (k == 1)
            t.sample(l, r, v);
        else
            consume(t.query(l, r));
    }
    consume(t.query(1, n));
}
