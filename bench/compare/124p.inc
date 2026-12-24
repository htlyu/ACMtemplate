void run(int mode) {
    int n = 400003, q = n * 2;
    string s(n, 'a');
    for (int i = 0; i < n; ++i)
        if (!mode)
            s[i] += i % 3;
        else if (mode == 1)
            s[i] = (char)(rng() % 2);
    if (mode == 2)
        for (int i = 465; i < n; i += 3731) s[i] = (char)rng();
    vector<array<int, 2>> pos(q);
    for (auto& [x, y] : pos) {
        x = rng() % (n + 1);
        y = rng() % (n + 1);
        if (!mode) y -= y % 3 - x % 3, y = min(n, y);
    }
    watch.start();
    SuffixLcp t(s);
    watch.split();
    for (auto [x, y] : pos) consume(t.lcp(x, y));
}