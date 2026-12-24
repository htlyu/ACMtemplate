void run(int mode) {
    int n = mode == 1 ? 3000000 : 500000, q = mode == 3   ? 3000000
                                              : mode == 1 ? 1000000
                                                          : 500000;
    vector<int> a(n + 1);
    for (int& x : a) x = (int)rng();
    if (mode == 2) iota(a.begin(), a.end(), LLONG_MIN);
    vector<pair<int, int>> op(q);
    for (auto& [l, r] : op) {
        l = 1 + rng() % n;
        r = mode == 2 ? min(n, l + (int)(rng() % 65)) : 1 + (int)(rng() % n);
        if (l > r) swap(l, r);
    }
    watch.start();
    BlockRmq s(a);
    watch.split();
    for (auto [l, r] : op) consume(s.query(l, r));
}
