void run(int mode) {
    int n = mode ? 100000 : 30007,
        q = mode == 2 ? 156
            : mode    ? 24000
                      : 12000,
        sigma = mode == 2 ? 1
                : mode    ? 26
                          : 3;
    string s(n, 'a');
    for (char& c : s) c += rng() % sigma;
    vector<tuple<int, int, string>> ops;
    for (int i = 0; i < q; ++i) {
        if (mode < 2 && i % 4 == 0) {
            u64 letter = rng();
            u64 index = rng();
            ops.emplace_back(index % n, -1, string(1, 'a' + letter % sigma));
            continue;
        }
        int len = mode == 2 ? 594 : 1 + rng() % (mode ? 9 : 14);
        int l = mode == 2 ? 0 : rng() % (n / 4),
            r = n - (mode == 2 ? 0 : rng() % (n / 4));
        int p = l + rng() % (r - l - len + 1);
        string t = s.substr(p, len);
        if (i % 3 == 2) t.back() = mode == 2 ? 'b' : 'a' + rng() % sigma;
        ops.emplace_back(l, r, t);
    }
    watch.start();
    BitsetMatcher m(s);
    watch.split();
    for (auto& [l, r, t] : ops) {
        if (r == -1)
            m.set(l, t[0]);
        else
            consume(m.count(l, r, t));
    }
}
