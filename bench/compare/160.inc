void run(int mode) {
    int n = mode == 0 ? 115200 : mode == 1 ? 185000 : 152000;
    vector<array<u64, 3>> q(n);
    for (auto& [v, x, k] : q) {
        v = rng();
        x = rng();
        if (mode == 2) v &= 0x1111111111111111ULL;
        k = mode == 1 ? rng() : 1 + rng() % (mode == 2 ? 65536 : 4096);
    }
    watch.start();
    XorBasis b;
    for (int i = 0; i < n; i++) {
        if (mode == 0 && i % 32 == 0) b = XorBasis{};
        auto [v, x, k] = q[i];
        consume(b.contains(i % 2 ? x : v));
        consume(b.insert(v));
        consume(b.max_xor(x));
        consume(b.kth(k, i % 2));
        if (i % 64 == 0) consume(b.min_xor());
    }
    consume(b.rank);
    consume(b.dependent);
}
