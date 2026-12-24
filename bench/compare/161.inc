void run(int mode) {
    int n = mode == 0 ? 90000 : mode == 1 ? 180000 : 210000;
    int t = mode == 2 ? n / 2 : n;
    vector<tuple<int, int, u64>> e;
    vector<u64> a(n + 1);
    for (auto& x : a) x = rng();
    for (int i = 2; i <= n; i++)
        if (mode != 2 || i != t + 1) {
            int p = mode == 0 ? 1 + rng() % (i - 1) : i - 1;
            e.emplace_back(p, i, a[p] ^ a[i]);
        }
    for (int i = 0; i < n * (mode == 1 ? 2 : 1); i++) {
        int u = 1 + rng() % t, v = 1 + rng() % t;
        u64 z = mode == 0 ? rng() & ((1ULL << 23) - 1) : mode == 1 ? rng() : 0;
        e.emplace_back(u, v, a[u] ^ a[v] ^ z);
    }
    if (mode == 2) e.emplace_back(n, n, ~0ULL);
    if (mode != 1) shuffle(e.begin(), e.end(), rng);
    watch.start();
    auto ans = max_xor_walk(n, e, 1, t);
    watch.stop();
    assert(ans);
    if (mode == 2) assert(*ans == (a[1] ^ a[t]));
    consume(ans);
}
