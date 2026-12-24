void run(int mode) {
    int n = mode == 0 ? 524287 : mode == 1 ? 1048576 : 2097151;
    int q = mode == 0 ? 300000 : mode == 1 ? 240000 : 160000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = rng() % 1000000;
    vector<array<int, 4>> operations(q);
    for (int i = 0; i < q; i++) {
        auto& [op, l, r, x] = operations[i];
        l = 1 + rng() % n;
        r = min<int>(n, l + rng() % 8);
        op = i % 5;
        if (mode == 0) op = i % 2 ? 0 : 2;
        if (mode == 1) op = i % 5 ? 3 : 1;
        if (mode == 2) r = min<int>(n, l + (1LL << (rng() % 19)) - 1);
        x = rng() % 10000;
        if (op == 4) x *= 50 * (r - l + 1);
    }
    watch.start();
    RangeAddTree t(a);
    watch.split();
    for (auto [op, l, r, x] : operations) {
        if (op == 0) t.add(l, r, x);
        if (op == 1) t.set(l, x);
        if (op == 2) consume(t.sum(l, r));
        if (op == 3) consume(t.maximum(l, r));
        if (op == 4) consume(t.max_right(l, r, x));
    }
}
