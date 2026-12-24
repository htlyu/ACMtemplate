void run(int mode) {
    int n = mode == 1 ? 500000 : 100000, q = mode == 1 ? 240000 : 100000;
    vector<int> a(n + 1);
    for (auto& x : a) x = (int)(rng() % 2000001) - 1000000;
    vector<array<int, 4>> op(q);
    for (int i = 0; i < q; i++) {
        auto& [k, l, r, v] = op[i];
        k = i % 4;
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        v = (int)(rng() % 1000001) - 500000;
        if (mode == 2) {
            k = i % 7 < 4 ? 0 : i % 7 - 3;
            if (k < 2)
                l = 1, r = n;
            else
                r = l;
        }
    }
    watch.start();
    HistoricalMax t(a);
    watch.split();
    for (auto [k, l, r, v] : op) {
        if (!k)
            t.add(l, r, v);
        else if (k == 1)
            t.assign(l, r, v);
        else if (k == 2)
            consume(t.maximum(l, r));
        else
            consume(t.historical_max(l, r));
    }
}
