void run(int mode) {
    int n = 340000, q = 3 * n;
    string s(n, 'x');
    for (int i = 0; i < n; ++i)
        s[i] = mode == 0   ? i % 13
               : mode == 1 ? (rng() % 137 == 0 ? char(rng()) : 'a')
                           : char(rng());
    vector<array<int, 4>> ops(q);
    for (auto& [a, b, c, d] : ops) {
        a = rng() % (n + 1);
        c = mode == 2 ? a : rng() % (n + 1);
        b = a + rng() % (n - a + 1);
        d = c + rng() % (n - c + 1);
    }
    watch.start();
    SuffixLcp t(s);
    watch.split();
    for (auto [a, b, c, d] : ops) consume(t.compare(a, b, c, d));
}