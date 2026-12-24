void run(int mode) {
    int h = mode ? 14 : 12, m = 1LL << h;
    vector<string> words(m, string(h, 'a') + "b");
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < h; ++j)
            words[i] += char('c' + ((i >> (mode == 2 ? h - 1 - j : j)) & 1));
    string text = words.front();
    vector<array<int, 4>> queries(100000);
    for (auto& [l, r, i, j] : queries) {
        l = 1 + rng() % m;
        r = 1 + rng() % m;
        if (l > r) swap(l, r);
        i = rng() % (h + 1);
        j = h + 1 + rng() % (h + 1);
    }
    vector<array<int, 3>> all(queries.size());
    watch.start();
    SamEndpos t(text, words);
    watch.split();
    for (int q = 0; q < ssize(queries); ++q) {
        auto [l, r, i, j] = queries[q];
        all[q] = t.query(l, r, i, j);
    }
    watch.stop();
    for (int q = 0; q < ssize(queries); ++q) {
        auto [l, r, i, j] = queries[q];
        int k = j - h - 1, step = 1LL << k;
        if (mode == 2) r = min(r, m >> k), step = 1;
        int first = 1 + (l + step - 2) / step * step;
        array<int, 3> ans{};
        if (first <= r) ans = {(r - first) / step + 1, 1, first};
        assert(all[q] == ans);
    }
    consume(all);
}