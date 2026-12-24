void run(int mode) {
    int n = mode == 1 ? 150000 : 100000, m = mode == 1 ? 180000 : 120000;
    vector<int> a(n + 1), c(m + 1);
    for (int i = 0; i < n; ++i)
        a[i + 1] = mode == 0   ? (rng() & (u64)LLONG_MAX)
                   : mode == 1 ? LLONG_MAX - i % 21
                               : (rng() & ((1LL << (i % 63)) - 1));
    for (int j = 0; j < m; ++j)
        c[j + 1] = mode == 0   ? 1LL << (62 - j % 63)
                   : mode == 1 ? j % 11 != 0
                               : (1LL << (rng() % 63)) - 1;
    auto check = a;
    auto prices = c;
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
    if (mode != 2)
        for (int i = 0; i < n; ++i)
            assert(ans[i + 1] == (mode ? (int)m : popcount((u64)check[i + 1])));
    else
        for (int i = 0; i < n; i += 977) {
            int count = 0;
            for (int k : span(prices).subspan(1))
                if (k <= check[i + 1]) check[i + 1] -= k, ++count;
            assert(count == ans[i + 1]);
        }
    consume(ans);
}