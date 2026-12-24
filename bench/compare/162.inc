void run(int mode) {
    int n = mode == 0 ? 145000 : mode == 1 ? 375000 : 230000;
    vector<u64> a(n + 1);
    vector<pair<int, int>> q(n + n / 3);
    for (auto& x : a) x = mode ? rng() : rng() & ((1ULL << 25) - 1);
    for (auto& [l, r] : q) {
        r = 1 + rng() % n;
        l = mode == 2 ? r - rng() % min(r, 6LL) : 1 + rng() % r;
    }
    watch.start();
    auto ans = range_xor_max(a, q);
    watch.stop();
    consume(ans);
}
