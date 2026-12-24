void run(int mode) {
    int n = mode == 0 ? 220004 : mode == 1 ? 8209 : 257, m = 220003, q = 720000;
    vector<pair<int, int>> e(m), a(q);
    int k = 0;
    for (int i = 0; i < m; ++i) {
        auto& [x, y] = e[i];
        if (mode == 2 && i == 0)
            x = 1, y = 2;
        else if (mode == 1 && i % 7 == 6)
            x = y = i % n + 1;
        else {
            x = (mode == 2 ? 3 : 1) + k++ % (mode == 2 ? n - 3 : n - 1);
            y = x + 1;
        }
        if (i & 1) swap(x, y);
    }
    for (auto& [l, r] : a) {
        l = rng() % m + 1;
        r = rng() % m + 1;
        if (l > r) swap(l, r);
    }
    watch.start();
    RangeComponents f(n, e);
    watch.split();
    for (auto [l, r] : a) consume(f.count(l, r));
}
