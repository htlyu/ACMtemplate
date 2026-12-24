void run(int mode) {
    int n = 350000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = !mode ? n - i : mode == 1 ? (i - 1) % 8192 : i - 1;
    if (mode == 1) shuffle(a.begin() + 1, a.end(), rng);
    vector<pair<int, int>> q(n);
    for (auto& [l, r] : q) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (!mode) r = n;
    }
    watch.start();
    PersistentMex t(a);
    watch.split();
    for (auto [l, r] : q) consume(t.query(l, r));
}