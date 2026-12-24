void run(int mode) {
    int b = mode == 0 ? 12 : mode == 1 ? 23 : 6;
    vector<u64> a(1LL << ((mode == 1 ? 24 : 22) - b));
    for (u64& x : a) {
        while (popcount(x) < b) x |= 1ULL << (rng() & 63);
    }
    u64 sum = 0x9e3779b97f4a7c15ULL;
    watch.start();
    for (u64 mask : a) for_each_submask(mask, [&](u64 s) { sum = rotl(sum, 7) + s; });
    watch.stop();
    consume(sum);
}
