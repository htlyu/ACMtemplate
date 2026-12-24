void run(int mode) {
    int n = 100000, m = 85000;
    vector<u64> a(n);
    for (int i = 0; i < n; ++i) {
        if (mode == 0) a[i] = i % 16 ? a[i - 1] : rng();
        if (mode == 1) a[i] = i < 64 ? 1ULL << i : (i & 1);
        if (mode == 2) a[i] = i < 64 ? 1ULL << i : rng() % 32;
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
