void run(int mode) {
    int n = 196609, q = mode == 2 ? 147456 : 160000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 2 ? i % 100003 : (int)(rng() % 1000001) - 500000;
    vector<array<int, 4>> op(q);
    for (int i = 0; i < q; ++i) {
        auto& [id, l, r, v] = op[i];
        l = 1 + rng() % n;
        r = mode ? min(n, l + (int)(rng() % 31)) : l;
        id = rng() % 10;
        v = (int)(rng() % 1000001) - 500000;
        if (mode == 2) {
            int h = i / 3;
            l = 1 + h % 4096;
            r = n - (h / 4096);
            if (i % 3 == 0) id = 2, v = 100000 - h;
            if (i % 3 == 1) id = 4, v = h;
            if (i % 3 == 2) id = 8;
        }
    }
    watch.start();
    SegmentBeats t(a);
    watch.split();
    for (auto [id, l, r, v] : op) {
        if (id == 0)
            t.add(l, r, v);
        else if (id < 3)
            t.chmin(l, r, v);
        else if (id < 5)
            t.chmax(l, r, v);
        else if (id == 5)
            t.insert(l, v);
        else if (id == 6)
            consume(t.cap_count(l));
        else {
            auto t0 = t.query(l, r);
            consume(t0.sum);
            consume(t0.history);
            consume(t0.mn);
            consume(t0.mx);
        }
    }
    auto z = t.query(1, n);
    consume(z.sum);
    consume(z.history);
}
