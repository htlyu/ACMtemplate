void run(int mode) {
    int n = mode == 1 ? 240000 : mode ? 200000 : 100000;
    int m = mode == 1 ? 140000 : 90000;
    int b = mode == 0 ? 30 : 64;
    vector<u64> a(n);
    vector<tuple<int, int, u64>> q(m);
    for (int i = 0; i < n; ++i)
        a[i] = mode == 2 ? ((rng() & 15) << 60) : (rng() >> (64 - b));
    for (auto& [l, r, x] : q) {
        l = rng() % n + 1;
        r = rng() % n + 1;
        if (l > r) swap(l, r);
        if (mode == 2 && (rng() & 1)) l = r;
        x = rng() % 2 ? a[rng() % n] : rng();
    }
    watch.start();
    PersistentTrie t(b, n);
    for (u64 x : a) t.append(x);
    watch.split();
    for (auto [l, r, x] : q) {
        consume(t.count(l, r, x));
        consume(t.max_xor(l, r, x));
    }
}
