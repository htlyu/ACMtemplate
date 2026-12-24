void run(int mode) {
    int n = 90001, len = 321, q = 120;
    string s(n, 'a');
    if (mode == 1)
        for (int i = 0; i < n; ++i) s[i] += i % 7;
    if (mode == 2)
        for (int i = 0; i < n; i += 701) s[i] = 'b';
    vector<string> patterns;
    for (int i = 0; i < q; ++i) {
        int p = rng() % (n - len);
        string text = s.substr(p, len);
        if (mode != 2 || i % 3 == 1) text[32 + rng() % (len - 64)] = 'z';
        patterns.push_back(text);
    }
    watch.start();
    BitsetMatcher t(s);
    watch.split();
    for (int i = 0; i < q; ++i) {
        auto& p = patterns[i];
        t.set(n - i - 1, i % 2 ? 'b' : 'a');
        if (i % 2)
            consume(t.count(i % 64, n - i % 64, p));
        else
            consume(t.shortest(231, p));
    }
}