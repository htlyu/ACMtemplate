void run(int mode) {
    int n = mode == 0 ? 40000 : 100000, m = mode == 0 ? 50000 : 100000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? (int)(rng() % 1000) - 500 : mode == 1 ? (int)(rng() % n) : 7;
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
    }
    watch.start();
    consume(mode_frequency(a, q));
}
