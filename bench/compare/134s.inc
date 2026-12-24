void run(int mode) {
    int n = mode ? 100000 : 30007,
        q = mode == 2 ? 180
            : mode    ? 4000
                      : 5000,
        sigma = mode == 2 ? 1
                : mode    ? 2
                          : 26;
    string s(n, 'a');
    for (char& c : s) c += rng() % sigma;
    vector<pair<int, string>> ops;
    for (int i = 0; i < q; ++i) {
        int len = mode == 2 ? 509 + i % 9 : 1 + rng() % (mode ? 17 : 10);
        string t = s.substr(rng() % (n - len + 1), len);
        if (i % 4 == 0) t.back() = 'z';
        int k = mode == 2 ? n / 2 : rng() % (mode ? 400 : 30) + 1;
        ops.emplace_back(k, t);
    }
    watch.start();
    BitsetMatcher m(s);
    watch.split();
    for (auto& [k, t] : ops) consume(m.shortest(k, t));
}
