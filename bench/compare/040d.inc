void run(int mode) {
    int n = mode == 1 ? 35000 : 22000, k = mode == 0 ? 8 : mode == 1 ? 12 : 48;
    vector<int> c(k + 1, LLONG_MAX), a(n + 1), expect(n + 1);
    auto amount = [](int t) { return 3 * ((1LL << t) - 1); };
    for (int t = 61; t > 0; --t) {
        c.push_back(amount(t) - amount(t - 1));
        c.insert(c.end(), k, amount(t - 1) + 1);
    }
    c.insert(c.end(), mode == 0 ? 12000 : 63000, 1);
    for (int i = 1; i <= n; ++i)
        a[i] = amount(expect[i] = mode == 2 ? 40 + rng() % 22 : 61);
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
    assert(ans == expect);
    consume(ans);
}