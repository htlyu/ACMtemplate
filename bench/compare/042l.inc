void run(int mode) {
    int n = mode == 1 ? 230000 : 45000, h = n / 2, q = mode == 1 ? 135000 : 65000;
    vector<int> p(n + 1);
    for (int i = 2; i <= n; ++i)
        p[i] = mode == 2 ? max(1LL, min(h, i - 1)) : (int)(rng() % min(h, i - 1) + 1);
    vector<array<int, 3>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [op, x, y] = ops[i];
        op = i % 10;
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (op < 2) x = h + 1 + rng() % h, y = 1 + rng() % h;
        if (mode == 2 && op > 2) x = n - rng() % 32;
    }
    watch.start();
#if BASELINE
    LinkCutTree t(n);
#else
    DynamicLca t(n);
#endif
    for (int i = 2; i <= n; ++i) t.link(i, p[i]);
    watch.split();
    for (auto [op, x, y] : ops) {
        if (op < 2) {
            consume(t.cut_parent(x));
            consume(t.link(x, y));
        } else
            consume(t.lca(x, y));
    }
}
