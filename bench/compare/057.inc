void run(int mode) {
    int n = mode == 0 ? 5500 : 17000, d = mode == 0 ? 5 : mode == 1 ? 9 : 14;
    vector a(n + 1, vector<int>(d + 1));
    for (auto& v : a)
        for (int& x : v) x = mode == 2 ? (int)(rng() % 5) : (int)rng();
    vector<pair<int, int>> probe(100000);
    for (auto& [i, j] : probe) i = 1 + rng() % n, j = 1 + rng() % n;
    watch.start();
    auto s = strict_dominance(a);
    watch.split();
    for (int i = 1; i <= n; ++i) {
        int count = 0;
        for (u64 x : s[i].w) count += popcount(x);
        consume(count);
    }
    for (auto [i, j] : probe) consume(s[i][j]);
}
