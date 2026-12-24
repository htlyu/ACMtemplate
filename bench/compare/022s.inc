void run(int mode) {
    int n = mode ? 200000 : 100000, q = 100000;
    vector<int> a(n + 1);
    for (auto& x : a)
        x = mode == 0 ? (int)(rng() % 8192) : mode == 1 ? (int)rng() : LLONG_MIN;
    vector<array<int, 4>> ops(q);
    for (auto& [l, r, k, x] : ops) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        k = 1 + rng() % (r - l + 1);
        x = mode == 0   ? (int)(rng() % 8193)
            : mode == 1 ? (int)rng()
                        : LLONG_MIN + (int)(rng() & 1);
    }
    watch.start();
    PersistentKth t(a, true);
    watch.split();
    for (auto [l, r, k, x] : ops) {
        consume(t.kth(l, r, k));
        consume(t.count_less(l, r, x));
        consume(t.top_sum(l, r, k));
    }
}
