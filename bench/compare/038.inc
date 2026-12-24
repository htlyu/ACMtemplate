void run(int mode) {
    int n = mode == 1 ? 180000 : 70000, q = n;
    vector<int> a(n + 1);
    for (auto& x : a) x = mode == 2 ? 1 : (int)(rng() % (n / 6));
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
