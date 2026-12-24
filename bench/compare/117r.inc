void run(int mode) {
    constexpr int n = 65536;
    vector<u64> a(n);
    for (int i = 0; i < n; ++i)
        a[i] = mode ? ~(u64(i) << 48) : u64(i) * 11995408973635179863ULL;

    watch.start();
    CarryTrie<64> t;
    int p = 0, q = 0;
    if (mode != 2)
        for (auto x : a) t.insert(p, x);
    if (mode != 2) watch.split();
    if (mode == 0) {
        for (int j = 0; j < 3; ++j)
            for (auto x : a) {
                t.insert(p, x);
                consume(t.sum(p));
                consume(t.count(p, x));
                consume(t.erase(p, x));
            }
    } else if (mode == 1) {
        t.increment(p);
        for (int i = n; i--;) {
            consume(t.count(p, a[i] + 1));
            consume(t.erase(p, a[i] + 1));
            consume(t.sum(p));
        }
    } else {
        for (u64 x : a) {
            t.insert(p, x);
            t.insert(q, x ^ (1ULL << 63));
            t.merge(p, q);
            t.increment(p);
            consume(q);
            consume(t.sum(p));
            consume(t.erase(p, x + 1));
            consume(t.sum(p));
            consume(t.erase(p, (x ^ (1ULL << 63)) + 1));
            consume(t.sum(p));
        }
    }
}
