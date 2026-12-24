void run(int mode) {
    int n = mode == 0 ? 100000 : 200000, q = 150000;
    vector<int> a(n), keys(q);
    for (int i = 0; i < n; ++i)
        a[i] = mode == 0   ? int64_t(rng())
               : mode == 1 ? i - 100000
                           : int64_t(rng() % 17) - 8;
    for (int& x : keys)
        x = mode == 0 ? int64_t(rng())
                      : int64_t(rng() % (mode == 1 ? n : 17)) - (mode == 1 ? 100000 : 8);
    auto make = [&](auto& t) {
        if constexpr (requires { t.build(span<const int>(a)); })
            t.build(a);
        else
            for (int x : a) t.insert(x);
    };
    watch.start();
    OrderedTreap t(173951);
    make(t);
    watch.split();
    for (int i = 0; i < q; ++i) {
        int x = keys[i];
        if (i % 4 == 0) consume(t.kth(i % n + 1));
        if (i % 4 == 1) consume(t.rank(x));
        if (i % 4 == 2) consume(t.predecessor(x));
        if (i % 4 == 3) consume(t.successor(x));
    }
}
