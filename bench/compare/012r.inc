void run(int mode) {
#if !BASELINE
    HashTable::gen.seed(712354 + mode);
#endif
    constexpr int n = 4096;
    constexpr u64 inv = 0xf1de83e19937733dULL;
    static_assert(inv * 0x9e3779b97f4a7c15ULL == 1);
    u64 step = mode == 0 ? u64(n) : mode == 1 ? inv : n * inv;
    vector<u64> keys(n);
    for (int i = 0; i < n; ++i) keys[i] = i * step;
    watch.start();
    HashTable t(n);
    for (int round = 0; round < (mode == 2 ? 36 : 3); ++round) {
        for (int i = 0; i < n; ++i) t[keys[i] + round] = i + 1;
        for (u64 x : keys) consume(t.get(x + round));
        t.clear();
        consume(t.contains(keys[round] + round));
    }
}
