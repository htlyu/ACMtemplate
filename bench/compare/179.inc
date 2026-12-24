void run(int mode) {
    int n = mode == 0 ? 16387 : 262147, q = mode == 0 ? 30000 : 8500;
    DynamicBitset b(n), a(n);
    for (int i = 0; i < n; i++) {
        if (rng() & 1) b.set(i);
        if (rng() % 7 == 0) a.set(i);
    }
    vector<pair<int, int>> op(q);
    for (auto& [k, i] : op) {
        k = mode == 2 ? 64 * int64_t(rng() % 257) - 8192
                      : int64_t(rng() % (n / 2)) - n / 4;
        i = rng() % n;
    }
    watch.start();
    for (auto [k, i] : op) {
        b <<= k;
        b ^= a;
        b.flip(i);
        consume(b.window(i - 30));
    }
    consume(b.w);
}
