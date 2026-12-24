void run(int mode) {
    int n = mode == 0 ? 18000 : 50000, q = mode == 0 ? 22000 : 50000;
    vector<int> a(n + 1);
    vector<array<int, 4>> ops(q);
    for (int& x : a) x = (int)(rng() % 200001) - 100000;
    for (auto& [t, l, r, x] : ops) {
        t = mode == 2 ? (rng() % 8 == 0) : (rng() & 1);
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (mode == 2) r = min(n, l + (int)(rng() % 40));
        x = t ? (int)(rng() % 200001) - 100000 : (int)(rng() % 401) - 200;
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
