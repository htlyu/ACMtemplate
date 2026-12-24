void run(int mode) {
    int n = mode == 0 ? 40000 : 100000, q = mode == 0 ? 50000 : 100000;
    vector<int> a(n + 1);
    vector<pair<int, int>> ask(q);
    for (int& x : a) x = mode == 0 ? rng() % 1500 : mode == 1 ? rng() % n : 7;
    for (auto& [l, r] : ask) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
    }
    watch.start();
    RangeMode data(a);
    watch.split();
    for (auto [l, r] : ask) consume(data.query(l, r));
}
