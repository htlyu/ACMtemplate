void run(int mode) {
    int n = 100000, q = 100000;
    string s(n, 'a');
    if (mode == 0) s[0] = 'b';
    if (mode == 1)
        for (int j = 0; j < n / 2; ++j) s[j] += rng() % 2;
    vector<array<int, 4>> operations(q);
    for (auto& [a, b, c, d] : operations) {
        a = rng() % (n / 2);
        b = a + 1 + rng() % (n / 4);
        c = n * 3 / 4 + rng() % (n / 4);
        d = c + 1 + rng() % (n - c);
    }
    if (mode == 2) {
        vector<string> words(n);
        watch.start();
        SamEndpos t(s, words);
        watch.split();
        for (auto [a, b, c, d] : operations) consume(t.query(a + 1, b, c, d));
    } else {
        watch.start();
        SamEndpos t(s);
        watch.split();
        for (auto [a, b, c, d] : operations) {
            consume(t.longest_prefix(a, b, c, d));
            consume(t.query(a + 1, b, c, d));
        }
    }
}
