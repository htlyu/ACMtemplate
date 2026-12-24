void run(int mode) {
    int n = mode == 0 ? 20000 : mode == 1 ? 32000 : 7000;
    vector<int> w(n + 1);
    vector<array<int, 2>> e;
    for (int i = 1; i <= n; ++i) {
        if (mode == 0) {
            w[i] = i == n ? LLONG_MAX - 1 : i == 1 ? 2 - LLONG_MAX : 0;
            if (i > 1) e.push_back({i, i - 1});
        } else if (mode == 1) {
            w[i] = i <= n / 2 ? 1 : -2;
            if (i <= n / 2)
                for (int j = 0; j < 4; ++j)
                    e.push_back({i, n / 2 + 1 + int64_t(rng() % (n / 2))});
            else if (i < n)
                e.push_back({i, i + 1});
        } else {
            w[i] = i % 3 ? int64_t(rng() % 121) : -int64_t(rng() % 220);
            for (int j = 0; j < 16; ++j) e.push_back({i, 1 + int64_t(rng() % n)});
            e.push_back({i, i % n + 1});
        }
    }
    watch.start();
    auto [gain, a] = maximum_closure(w, e);
    watch.stop();
    vector<char> selected(n + 1);
    i128 sum = 0;
    for (int i : a) {
        assert(1 <= i && i <= n && !selected[i]);
        selected[i] = 1;
        sum += w[i];
    }
    assert(gain == sum);
    for (auto [u, v] : e) assert(!selected[u] || selected[v]);
    consume(gain);
    consume(selected);
}
