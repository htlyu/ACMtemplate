void run(int mode) {
    int n = mode == 0 ? 18000 : 42000, m = mode == 0 ? 22000 : 46000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = (int)(rng() % n) - (mode == 0 ? n / 2 : 0);
    vector<array<int, 3>> ops(m);
    for (auto& [op, x, y] : ops) {
        op = rng() % 100 < 35 ? 'R' : 'Q';
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (op == 'Q') {
            if (x > y) swap(x, y);
            if (mode == 2) y = min(n, x + (int)(rng() % 60));
        } else if (mode == 0)
            y -= n / 2;
    }
    watch.start();
    consume(distinct_with_updates(a, ops));
}
