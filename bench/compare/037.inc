void run(int mode) {
    int n = mode == 1 ? 350000 : 100000, q = mode == 1 ? 200000 : 100000;
    vector<array<int, 4>> op(q);
    for (int i = 0; i < q; i++) {
        auto& [k, l, r, v] = op[i];
        k = i % 5;
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        v = k < 2 ? (int)(rng() % 1000001) - 500000 : rng() % 1000;
        if (mode == 2) {
            if (k == 1 || k == 3)
                l = 1, r = n;
            else if (k == 4)
                r = l;
        }
    }
    watch.start();
    HistoricalSum t(n);
    watch.split();
    for (auto [k, l, r, v] : op) {
        if (k < 2)
            t.add(l, r, v);
        else if (k < 4)
            t.sample(l, r, v);
        else
            consume(t.query(l, r));
    }
}
