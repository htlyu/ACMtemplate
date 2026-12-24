void run(int mode) {
    int b = mode == 2 ? 20 : 317, f = b + (mode != 0), d = mode == 2 ? 9500 : 317;
    int n = d * f, m = b * b;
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
