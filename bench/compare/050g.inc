void run(int mode) {
    int n = mode == 1 ? 96000 : 100000, m = mode == 2 ? 240000 : 98000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        if (mode == 0) {
            u64 value = rng();
            u64 shift = rng();
            a[i] = value % (1LL << (shift % 16));
        }
        if (mode == 1) a[i] = LLONG_MAX - (i - 1) / 400;
        if (mode == 2) a[i] = 1 + (rng() % 1024);
    }
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
        if (mode == 2) y = n;
    }
    watch.start();
    consume(mode_frequency(a, q));
}
