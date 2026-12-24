void run(int mode) {
    int n = 95000, m = mode == 0 ? 3500 : 80000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0   ? (int)rng()
               : mode == 1 ? (int)(rng() % 128)
                           : (int)(rng() % n) - n / 2;
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
        if (mode == 2) y = min(n, x + (int)(rng() % 50));
    }
    watch.start();
    consume(mode_frequency(a, q));
}
