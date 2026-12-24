void run(int mode) {
    int n = mode == 1 ? 100000 : 30000, q = mode == 1 ? 90000 : 45000;
    vector<int> p(n + 1), a(n + 1);
    for (int i = 2; i <= n; ++i) p[i] = mode == 2 ? i - 1 : rng() % (i - 1) + 1;
    for (int& z : a) z = rng();
    vector<array<int, 4>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [x, y, m, v] = ops[i];
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (mode == 2 && i % 3) x = 1, y = n;
        m = i % 3 ? (int)rng() : 1;
        v = i % 5 ? (int)rng() : 0;
    }
    watch.start();
    LinkCutTree t(a, mode == 1 ? LLONG_MAX : 51061);
    for (int i = 2; i <= n; ++i) t.link(i, p[i]);
    watch.split();
    for (int i = 0; i < q; ++i) {
        auto [x, y, m, v] = ops[i];
        if (i % 3)
            consume(t.path_affine(x, y, m, v));
        else {
#if BASELINE
            consume(*t.path_sum(x, y));
#else
            consume(*t.query(x, y));
#endif
        }
    }
}
