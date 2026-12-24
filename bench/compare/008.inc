void run(int mode) {
    int n = mode == 1 ? 125000 : 200000;
    int k = mode == 0 ? 3 : mode == 1 ? 32 : 2;
    int q = mode == 1 ? 180000 : 600000;
    vector<array<int, 3>> op(q);
    for (auto& [x, y, w] : op) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        w = mode == 2 ? 1 - ((x ^ y) & 1) : rng() % k;
    }
    watch.start();
    RelationDsu d(n, k);
    watch.split();
    if (mode == 2)
        for (int i = 1; i < n; ++i) consume(d.unite(i, i + 1, 1));
    for (int i = 0; i < q; ++i) {
        auto [x, y, w] = op[i];
        if (i % 3)
            consume(d.unite(x, y, w));
        else
            consume(d.relation(x, y));
    }
}
