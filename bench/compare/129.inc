void run(int mode) {
    int n = mode ? 500000 : 75000, m = mode == 1 ? 2000 : mode == 2 ? 50000 : 4000;
    int k = mode == 1 ? 25 : mode == 2 ? 1 : 10, q = mode == 1 ? 500000 : 100000;
    int sigma = mode == 2 ? 1 : mode ? 26 : 4;
    string text(n, 'a');
    vector<string> words(m, string(k, 'a'));
    for (char& c : text) c += rng() % sigma;
    for (auto& s : words)
        for (char& c : s) c += rng() % sigma;
    if (mode == 1)
        for (int i = 0; i < m; i += 4) words[i] = text.substr(i * k, k);
    if (mode == 2)
        for (int i = 0; i < m; i += 8) words[i].back() = 'b';
    vector<array<int, 4>> ops(q);
    for (auto& [l, r, i, j] : ops) {
        l = rng() % m + 1;
        r = rng() % m + 1;
        if (l > r) swap(l, r);
        i = rng() % n;
        j = min(n, i + 1 + (int)(rng() % (mode == 1 ? 6 : mode == 2 ? 1 : 12)));
    }
    watch.start();
    SamEndpos t(text, words);
    watch.split();
    for (auto [l, r, i, j] : ops) consume(t.query(l, r, i, j));
}
