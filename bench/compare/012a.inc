void run(int mode) {
#if !BASELINE
    HashTable::gen.seed(712354 + mode);
#endif
    int n = mode ? 90000 : 7, m = mode == 2 ? 773 : n + 1;
    vector<u64> key(n);
    for (int i = 0; i < n; ++i) key[i] = mode == 1 ? u64(i) << 41 : rng();
    int rounds = mode ? 1 : 40000;
    watch.start();
    while (rounds--) {
        HashTable h(m);
        for (int i = 0; i < n; ++i) h[key[i] + rounds] = i + 1;
        for (int i = 0; i < n; ++i) {
            int x = h.get(key[i] + rounds);
            assert(x == i + 1);
            consume(x);
        }
        h.clear();
        consume(h.get(key[0] + rounds));
    }
}
