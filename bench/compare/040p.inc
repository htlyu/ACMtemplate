void run(int mode) {
    int n = mode == 1   ? 160000
            : mode == 2 ? 12000
                        : 60000,
        q = mode == 1   ? 120000
            : mode == 2 ? 60
                        : 60000;
    vector<int> a(n + 1), c(q + 1);
    for (int i = 1; i <= n; ++i) a[i] = rng() % (1LL << 30);
    for (int i = 0; i < q; ++i)
        c[i + 1] = mode == 2 ? 1LL << (29 - i % 30) : (int)(rng() % 1000000000);
    watch.start();
#if BASELINE
    auto ans = [&] {
        OrderedTreap t(1234);
        for (int i = 1; i <= n; ++i) t.insert(a[i]);
        for (int j = 1; j < ssize(c); ++j) t.subtract_ge(c[j]);
        return t.subtraction_counts();
    }();
#else
    auto ans = purchases(move(a), move(c));
#endif
    watch.stop();
    consume(ans);
}
