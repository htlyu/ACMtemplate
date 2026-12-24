void run(int mode) {
    int n = 50000, q = 38000;
    vector<int> a(n + 1);
    vector<array<int, 4>> ops(q);
    for (int& x : a) x = mode == 0 ? rng() : 0;
    for (int i = 0; i < q; ++i) {
        int t = (i % 10 < (mode == 0   ? 9
                           : mode == 1 ? 2
                                       : 5)),
            l = 1 + rng() % n, r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (mode == 2 && i % 10 < 8) l = 1, r = n;
        int x = mode == 1 ? (int)(rng() % 11) - 5 : (int)rng();
        ops[i] = {t, l, r, x};
    }
    watch.start();
    RangeBlocks data(a);
    watch.split();
    for (auto [t, l, r, x] : ops)
        if (t)
            consume(data.count_less(l, r, x));
        else
            data.add(l, r, x);
    watch.stop();
#if BASELINE
    int b = data.len;
#else
    int b = data.b;
#endif
    for (int i = 1; i <= n; ++i) consume(data.a[i] + data.tag[(i - 1) / b]);
}
