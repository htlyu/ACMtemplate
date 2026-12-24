void run(int mode) {
    int n = mode == 1 ? 500000 : 200000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0   ? (int)(rng() % (n + 1))
               : mode == 1 ? i - 1
               : i % 2     ? 0
                           : LLONG_MIN;
    if (mode == 1) shuffle(a.begin() + 1, a.end(), rng);
    vector<pair<int, int>> queries(n);
    for (auto& [l, r] : queries) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
    }
    watch.start();
    PersistentMex t(a);
    watch.split();
    for (auto [l, r] : queries) consume(t.query(l, r));
}
