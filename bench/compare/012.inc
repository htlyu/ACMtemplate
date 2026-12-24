void run(int mode) {
#if !BASELINE
    HashTable::gen.seed(712354 + mode);
#endif
    if (mode == 3) {
        vector<u64> key(512);
        for (auto& x : key) x = rng();
        watch.start();
        HashTable t(1000003);
        for (int i = 0; i < 512; ++i) {
            for (u64 x : key) t[x + i] = i;
            for (u64 x : key) consume(t.get(x + i));
            t.clear();
        }
        return;
    }
    int n = mode == 0 ? 100000 : mode == 1 ? 500000 : 4096;
    int b = mode == 2 ? 4096 : n + 7;
    vector<u64> key(n);
    for (int i = 0; i < n; ++i) key[i] = mode == 2 ? (u64)i * b : rng();
    watch.start();
    HashTable t(b);
    for (int round = 0; round < (mode == 1 ? 2 : 3); ++round) {
        for (u64 x : key) ++t[x + round];
        for (u64 x : key) consume(t.get(x + round));
        t.clear();
        consume(t.contains(key[0] + round));
    }
}
