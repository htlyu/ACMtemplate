void run(int mode) {
    int n = 48000, m = 53000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = (int)rng();
    vector<array<int, 3>> ops(m);
    for (auto& [op, x, y] : ops) {
        op = rng() % 100 < (mode == 0 ? 0 : mode == 1 ? 93 : 5) ? 'R' : 'Q';
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (op == 'Q') {
            if (x > y) swap(x, y);
        } else {
            if (mode == 1) x = x % 3 + 1;
            y = (int)rng();
        }
    }
    watch.start();
    consume(distinct_with_updates(a, ops));
}
