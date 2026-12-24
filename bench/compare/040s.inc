void run(int mode) {
    int n = 120000, q = 150000;
    vector<int> a(n), c(q);
    for (int i = 0; i < n; ++i)
        a[i] = mode == 0   ? LLONG_MAX
               : mode == 1 ? (i % 2 ? LLONG_MIN : LLONG_MAX)
                           : 10000000 + i;
    for (int i = 0; i < q; ++i)
        c[i] = mode == 0 ? 0 : mode == 1 ? 1 : i == 0 ? LLONG_MAX : 20000000 + i;
    watch.start();
    OrderedTreap t(1234);
    for (int x : a) t.insert(x);
    watch.split();
    for (int x : c) t.subtract_ge(x);
    auto ans = t.subtraction_counts();
    watch.stop();
    consume(ans);
}
