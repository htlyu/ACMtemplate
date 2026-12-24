void run(int mode) {
    int n = mode == 0 ? 319 : 131075, q = mode ? 15000 : 533333;
    DynamicBitset b(n);
    for (int i = 0; i < n; ++i) b.set(i, rng() & 1);
    vector<pair<int, int>> op(q);
    for (auto& [k, i] : op) {
        k = mode == 0   ? int64_t(rng() % 683) - 341
            : mode == 1 ? int64_t(rng() % 127) - 63
                        : (rng() % 8 ? 0 : int64_t(rng() % (2 * n)) - n);
        i = rng() % n;
    }
    watch.start();
    for (auto [k, i] : op) {
        b >>= k;
        b.flip(i);
        consume(b.window(i - 27));
    }
    consume(b.w);
}
