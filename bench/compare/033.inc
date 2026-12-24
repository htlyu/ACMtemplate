void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 400000 : 200000;
    vector<pair<int, int>> ops(n);
    for (int i = 1; i <= n; ++i) {
        int x = 1 + rng() % n;
        int h = 1 + rng() % 1000000000;
        if (mode == 2) x = i, h = x * x;
        ops[i - 1] = {x, h};
    }
    watch.start();
    VisibleSlopes t(n);
    for (auto [x, h] : ops) {
        t.set(x, h);
        consume(t.visible());
    }
}
