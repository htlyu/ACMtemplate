void run(int mode) {
    int n = mode == 1 ? 1500000 : 300000, q = mode == 3   ? 3000000
                                              : mode == 1 ? 1000000
                                                          : 500000;
    vector<int> a(n + 1);
    for (int& x : a) x = mode == 2 ? 1 : (int)rng();
    vector<pair<int, int>> op(q);
    for (auto& [l, r] : op) {
        l = 1 + rng() % n;
        r = mode == 2 ? min(n, l + (int)(rng() % 65)) : 1 + (int)(rng() % n);
        if (l > r) swap(l, r);
    }
    watch.start();
    SparseTable s(a, mode != 2);
    watch.split();
    for (auto [l, r] : op) consume(s.arg_query(l, r));
}
