void run(int mode) {
    int n = 100000, q = 300000;
    vector<int> a(n + 1);
    for (int& x : a) x = rng() % 10000;
    vector<array<int, 3>> op(q);
    for (auto& [l, r, v] : op) {
        l = rng() % n + 1;
        r = min(n, l + (int)(rng() % (mode == 2 ? n : 24)));
        v = rng() % 10000;
    }
    watch.start();
    RangeAddTree t(a);
    watch.split();
    for (int i = 0; i < q; ++i) {
        auto [l, r, v] = op[i];
        if (mode == 1) {
            if (i % 5)
                consume(t.maximum(l, r));
            else
                t.set(l, v);
        } else if (i & 1)
            consume(t.sum(l, r));
        else
            t.add(l, r, v);
    }
}
