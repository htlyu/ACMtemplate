void run(int mode) {
    int n = mode == 1 ? 4000 : mode ? 20000 : 1500;
    int q = mode == 1 ? 180 : mode ? 2400 : 400;
    int b = mode == 0 ? 30 : 64;
    vector<u64> a(n + q);
    for (u64& x : a) x = mode == 2 ? (rng() & 31) << (b - 5) : rng() >> (64 - b);
    watch.start();
    XorTrie t(b);
#if BASELINE
    auto put = [&](u64 x) { t.insert(x); };
    auto remove_one = [&](u64 x) { return t.erase(x); };
#else
    auto put = [&](u64 x) { t.add(x); };
    auto remove_one = [&](u64 x) { return t.add(x, -1); };
#endif
    for (int i = 0; i < n; ++i) put(a[i]);
    watch.split();
    for (int i = 0; i < q; ++i) {
        consume(remove_one(a[i]));
        put(a[n + i]);
        consume(t.minimax());
    }
}
