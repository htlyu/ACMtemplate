void run(int mode) {
    int n = mode ? 1000003 : 250009, q = mode ? 1000000 : 400003;
    string s(n, 0);
    for (int i = 0; i < n; ++i) s[i] = mode == 2 ? (i % 2 ? 0 : 255) : rng() % 256;
    vector<array<int, 3>> ops(q);
    for (auto& [l, m, r] : ops) {
        l = rng() % (n + 1);
        r = mode == 2 ? min(n, l + (int)(rng() % 257)) : (int)(rng() % (n + 1));
        if (l > r) swap(l, r);
        m = l + rng() % (r - l + 1);
    }
    watch.start();
    StringHash h(s);
    watch.split();
    for (auto [l, m, r] : ops) {
        consume(h.get(l, r));
        consume(h.combine(h.get(l, m), h.get(m, r), r - m));
    }
}
