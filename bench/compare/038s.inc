void run(int mode) {
    int n = 150000, q = mode == 2 ? 2000 : 150000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? i : mode == 1 ? (int)rng() : (int)(rng() % 13);
    vector<array<int, 4>> ask(q);
    for (auto& [l, r, x, y] : ask) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (x > y) swap(x, y);
    }
    watch.start();
    auto ans = suffix_cover_sums(a, ask);
    watch.stop();
    consume(ans);
}
