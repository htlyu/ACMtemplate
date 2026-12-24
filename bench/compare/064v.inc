void run(int mode) {
    int n = mode == 0 ? 320000 : mode == 1 ? 240000 : 147000;
    vector<array<int, 3>> e;
    for (int i = 1; i < n; i++)
        if (!mode || i % (n / 2) || mode == 1)
            e.push_back({i, i + 1, mode == 1 ? i : n - i});
    i128 truth = (i128)n * (n - 1) / 2;
    if (mode) {
        for (int j = 0; j < 400000; ++j) {
            int u = 1 + rng() % n, v = 1 + rng() % n;
            if (mode == 2 && ((u <= n / 2) != (v <= n / 2))) v = u;
            e.push_back({u, v, LLONG_MAX});
        }
        shuffle(e.begin(), e.end(), rng);
    }
    watch.start();
    auto a = boruvka(n, e);
    watch.stop();
    assert(mode == 2 ? !a : a && *a == truth);
    consume(bool(a));
    consume(a.value_or(0));
}
