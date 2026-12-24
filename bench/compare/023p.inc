void run(int mode) {
    int n = 400000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = (i - 1) % (mode == 2 ? n / 4 : n);
    if (mode == 1) shuffle(a.begin() + 2, a.end(), rng);
    vector<pair<int, int>> ask(n);
    for (auto& [l, r] : ask) {
        if (!mode) l = 1, r = 1 + rng() % n;
        if (mode == 1) l = 1 + rng() % n, r = 1 + rng() % n;
        if (mode == 2) l = 1 + rng() % (n / 2), r = l + n / 4 - 1 - rng() % 20;
        if (l > r) swap(l, r);
    }
    watch.start();
    PersistentMex t(a);
    watch.split();
    for (auto [l, r] : ask) consume(t.query(l, r));
}
