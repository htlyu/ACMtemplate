void run(int mode) {
    int n = 120000, q = 150000;
    vector<int> a(n + 1), c(q + 1);
    for (int i = 0; i < n; ++i)
        a[i + 1] = mode == 0   ? LLONG_MAX
                   : mode == 1 ? (i % 2 ? LLONG_MIN : LLONG_MAX)
                               : 10000000 + i;
    for (int i = 0; i < q; ++i)
        c[i + 1] = mode == 0 ? 0 : mode == 1 ? 1 : i == 0 ? LLONG_MAX : 20000000 + i;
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
