void run(int mode) {
    int n = mode == 0 ? 200000 : mode == 1 ? 500000 : 262147;
    int q = mode == 0 ? 150000 : mode == 1 ? 180000 : 196608;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 2 ? i : int64_t(rng() % 2000001) - 1000000;
    vector<array<int, 4>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [id, l, r, v] = ops[i];
        id = rng() % 5;
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (mode == 1 && i % 8) r = min<int>(n, l + rng() % 65);
        v = int64_t(rng() % 2000001) - 1000000;
        if (mode == 2) {
            int h = i / 4;
            id = i % 4;
            l = 1;
            r = n;
            if (id == 0) v = h % 2 ? -31 : 31;
            if (id == 1) v = n - 1 - h + (h % 2 ? 0 : 31);
            if (id == 2) l = n - h;
            if (id == 3) r = l = 1 + rng() % n;
        }
    }
    watch.start();
    SegmentBeats t(a);
    watch.split();
    for (auto [id, l, r, v] : ops) {
        if (id == 0)
            t.add(l, r, v);
        else if (id == 1)
            t.chmin(l, r, v);
        else {
            auto z = t.query(l, r);
            consume(z.sum);
            consume(z.mx);
            consume(z.history);
        }
    }
    auto z = t.query(1, n);
    consume(z.sum);
    consume(z.mx);
    consume(z.history);
}
