void run(int mode) {
    int n = mode == 0 ? 250000 : mode == 1 ? 1500000 : 524288;
    int q = mode == 1 ? 3000000 : 1000000;
    vector<pair<int, int>> op(q);
    for (auto& [x, y] : op) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
    }
    watch.start();
    Dsu d(n);
    watch.split();
    if (mode == 2)
        for (int w = 1; w < n; w *= 2)
            for (int x = 1; x <= n; x += 2 * w) consume(d.unite(x, x + w));
    for (int i = 0; i < q; ++i) {
        auto [x, y] = op[i];
        if (mode != 2 && i % 5 < 3)
            consume(d.unite(x, y));
        else if (i % 2)
            consume(d.same(x, y));
        else
            consume(d.size(x));
    }
}
