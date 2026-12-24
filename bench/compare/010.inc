void run(int mode) {
    int n = mode == 0 ? 30000 : mode == 1 ? 100000 : 65536;
    int q = mode == 1 ? 150000 : 50000;
    vector<int> key(n);
    for (int i = 0; i < n; ++i) key[i] = mode == 2 ? LLONG_MIN + i : (int)rng();
    key.back() = LLONG_MAX;
    vector<array<int, 3>> op(q);
    for (auto& [x, y, w] : op) {
        x = key[rng() % n];
        y = key[rng() % n];
        w = (int)rng();
    }
    watch.start();
    XorDsu d;
    if (mode == 2)
        for (int w = 1; w < n; w *= 2)
            for (int i = 0; i < n; i += 2 * w) consume(d.unite(key[i], key[i + w], w));
    for (int i = 0; i < q; ++i) {
        auto [x, y, w] = op[i];
        if (mode != 2 && i % 2)
            consume(d.unite(x, y, w));
        else
            consume(d.difference(x, y));
    }
}
