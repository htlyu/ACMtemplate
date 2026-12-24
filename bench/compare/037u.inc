void run(int mode) {
    int n = 177146 + mode, q = 160000;
    vector<array<int, 4>> op(q);
    for (int i = 0; i < q; i++) {
        auto& [k, l, r, v] = op[i];
        k = i % 4;
        l = i % 12 < 8 ? 1 : 1 + rng() % n;
        r = n;
        if (k == 3) {
            int x = 1 + rng() % n;
            if (i % 12 < 8) l = r = x;
        }
        v = k < 2 ? (int)(rng() % 100000001) - 50000000 : rng() % 10000000;
    }
    watch.start();
    HistoricalSum t(n);
    watch.split();
    for (auto [k, l, r, v] : op) {
        if (k < 2)
            t.add(l, r, v);
        else if (k == 2)
            t.sample(l, r, v);
        else
            consume(t.query(l, r));
    }
}
