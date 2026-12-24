void run(int mode) {
    int bits = mode == 0 ? 1327 : mode == 1 ? 2816 : 1000003;
    int n = mode == 0 ? 1040 : mode == 1 ? 2080 : 128;
    int w = (bits + 63) / 64;
    vector a(n, vector<u64>(w));
    for (int i = 0; i < n; i++) {
        if (mode == 2) {
            int b = rng() % bits;
            a[i][b / 64] = 1ULL << (b % 64);
            a[i][0] ^= rng();
        } else
            for (auto& x : a[i]) x = rng();
        if (bits % 64) a[i].back() |= ~0ULL << (bits % 64);
    }
    watch.start();
    WideXorBasis b(bits);
    for (int i = 0; i < n; i++) consume(b.insert(a[i]));
    watch.split();
    auto x = b.max_xor();
    watch.stop();
    consume(x);
    consume(b.rank);
}
