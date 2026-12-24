void run(int mode) {
    int n = mode == 2 ? LLONG_MAX : mode ? 1 << 19 : 1 << 16;
    int q = mode == 2 ? 160000 : 40000;
    vector<array<int, 4>> inputs(q);
    for (auto& [l, r, x, a] : inputs) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (mode == 2) l = 1, r = n;
        x = LLONG_MAX - rng() % (mode == 1 ? INT32_MAX : 100);
        a = 1 + rng() % n;
    }
    watch.start();
    PersistentRangeAdd t(n);
    watch.split();
    int v = 0;
    for (auto [l, r, x, a] : inputs) {
        v = t.add(v, l, r, x);
        consume(t.sum(v, 1, a));
        if (!mode)
            v = t.add(v, l, r, -x);
        else
            v = 0;
    }
}
