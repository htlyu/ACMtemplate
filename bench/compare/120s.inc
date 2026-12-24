void run(int mode) {
    int n = 100000, m = 85000;
    vector<u64> a(n);
    for (int i = 0; i < n; ++i) {
        if (mode == 0) a[i] = (rng() & 0xffff) * 0x100000001ULL;
        if (mode == 1) {
            u64 lo = rng();
            u64 hi = rng();
            a[i] = (lo & 1) | (hi & (1ULL << 63));
        }
        if (mode == 2) a[i] = i < 64 ? (1ULL << i) : 0;
    }
    vector<tuple<int, int, u64>> queries(m);
    for (auto& [l, r, x] : queries) {
        r = rng() % n + 1;
        l = rng() % r + 1;
        if (mode == 2 && (rng() & 1)) l = 1;
        x = rng() % 2 ? a[rng() % n] : rng();
    }
    watch.start();
    PersistentTrie t(64, n);
    for (u64 x : a) t.append(x);
    watch.split();
    for (auto [l, r, x] : queries) {
        consume(t.count(l, r, x));
        consume(t.max_xor(l, r, x));
    }
}
