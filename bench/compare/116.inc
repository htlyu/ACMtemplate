void run(int mode) {
    int n = mode == 1 ? 150000 : mode ? 200000 : 100000;
    int b = mode == 0 ? 30 : 64;
    vector<u64> a(n), q(n);
    for (int i = 0; i < n; ++i) {
        a[i] = mode == 2 ? ((rng() & 15) << 60) : (rng() >> (64 - b));
        q[i] = rng();
    }
    watch.start();
    XorTrie t(b);
#if BASELINE
    auto put = [&](u64 x) { t.insert(x); };
    auto remove_one = [&](u64 x) { return t.erase(x); };
#else
    auto put = [&](u64 x) { t.add(x); };
    auto remove_one = [&](u64 x) { return t.add(x, -1); };
#endif
    for (u64 x : a) put(x);
    watch.split();
    consume(t.minimax());
    for (int i = 0; i < n; ++i) {
        consume(t.max_xor(q[i]));
        if (i % 3 == 0) {
            consume(t.count(a[i]));
            consume(remove_one(a[i]));
        }
        if (i % 7 == 0) consume(remove_one(q[i]));
    }
    consume(t.minimax());
    for (int i = 0; i < n; i += 3) put(a[i]);
    consume(t.minimax());
}
