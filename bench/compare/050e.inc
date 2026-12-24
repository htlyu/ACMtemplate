void run(int mode) {
    int b = 317, f = mode == 0 ? 2 * b : mode == 1 ? 2 * b + 1 : 3 * b + 1;
    int n = 100000 / f * f, m = b * b;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        a[i] = (i - 1) / f;
        swap(a[i], a[rng() % i + 1]);
    }
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
    }
    watch.start();
    consume(mode_frequency(a, q));
}
