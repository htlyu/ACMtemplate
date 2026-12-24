void run(int mode) {
    int n = mode == 0 ? 130000 : 100000, m = mode == 0 ? 5000 : 95000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 1 ? (int)(rng() % 10000) : LLONG_MAX - (int)(rng() % n);
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
        if (mode == 2) y = min(n, x + (int)(rng() % 35));
    }
    watch.start();
    consume(max_frequency_product(a, q));
}
