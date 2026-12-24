void run(int mode) {
    int n = mode == 1 ? 200000 : 100000, q = mode == 1 ? 250000 : 150000;
    vector<int> a(n);
    vector<array<int, 2>> ops(q);
    for (int i = 0; i < n; ++i)
        a[i] = mode == 0 ? (int)(rng() % (3 * n)) : mode == 1 ? i : i % 11 - 5;
    for (int i = 0; i < q; ++i)
        ops[i] = {mode == 2 ? (int)(rng() % 13) - 6 : (int)(rng() % (2 * n)),
                  (int)(rng() % n) + 1};
    watch.start();
    OrderedTreap t(1234);
    for (int x : a) t.insert(x);
    watch.split();
    for (int i = 0; i < q; ++i) {
        auto [x, k] = ops[i];
        if (i % 4 == 0) consume(t.insert(x));
        if (i % 4 == 1) consume(t.erase(x));
        if (i % 4 == 2) consume(t.kth(k)), consume(t.rank(x));
        if (i % 4 == 3) consume(t.predecessor(x)), consume(t.successor(x));
    }
    consume(t.size());
}
