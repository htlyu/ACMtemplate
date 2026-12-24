void run(int mode) {
    int n = 200000;
    vector<pair<int, int>> ops(n);
    for (int i = 1; i <= n; ++i) {
        int x = mode == 2 ? 1 : 1 + rng() % n;
        int h = mode == 0 ? x * x + i % 2 : i % 2 * LLONG_MAX;
        if (mode == 1) h = LLONG_MAX - (int)(rng() % 10000);
        ops[i - 1] = {x, h};
    }
    watch.start();
    VisibleSlopes t(n);
    for (int i = 1; i <= n; ++i) t.set(i, i * i);
    watch.split();
    for (auto [x, h] : ops) {
        t.set(x, h);
        consume(t.visible());
    }
}
