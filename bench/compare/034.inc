void run(int mode) {
    int n = mode == 1 ? 500000 : 100000, q = mode == 1 ? 150000 : 100000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = mode == 2 ? i % 2 : rng() % 100000;
    vector<array<int, 4>> op(q);
    for (int i = 0; i < q; ++i) {
        auto& [id, l, r, v] = op[i];
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        id = rng() % 10;
        v = (int)(rng() % 100001) - 50000;
        if (id == 0 || id == 1) v /= 10;
        if (mode == 2) {
            id = i % 10;
            if (id < 7) l = 1, r = n;
            if (id == 2 || id == 3) v = i % 2;
            if (id == 4 || id == 5) v = -(i % 2);
        }
    }
    watch.start();
    SegmentBeats t(a);
    watch.split();
    for (auto [id, l, r, v] : op) {
        if (id < 2)
            t.add(l, r, v);
        else if (id < 4)
            t.chmin(l, r, v);
        else if (id < 6)
            t.chmax(l, r, v);
        else if (id == 6)
            t.insert(l, v);
        else if (id == 7)
            consume(t.cap_count(l));
        else {
            auto z = t.query(l, r);
            consume(z.sum);
            consume(z.mx);
            consume(z.mn);
            consume(z.history);
        }
    }
    consume(t.query(1, n).sum);
}
