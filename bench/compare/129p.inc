void run(int mode) {
    int n = mode ? 100000 : 40000;
    string s(n, 'a');
    for (char& c : s) c += rng() % (mode == 2 ? 1 : mode ? 2 : 26);
    vector<array<int, 4>> ops(n);
    for (auto& [a, b, c, d] : ops) {
        a = rng() % n;
        b = rng() % n;
        c = rng() % n;
        d = rng() % n;
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        ++b;
        ++d;
    }
    watch.start();
    SamEndpos t(s);
    watch.split();
    for (auto [a, b, c, d] : ops) {
        consume(t.longest_prefix(a, b, c, d));
        consume(t.query(a + 1, b, c, min(d, c + 1 + (a % 9))));
    }
}
