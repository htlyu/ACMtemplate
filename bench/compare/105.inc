void run(int mode) {
    int n = mode == 0 ? 16000 : mode == 1 ? 60000 : 100000;
    vector<int> w(n + 1);
    vector<array<int, 2>> e;
    for (int i = 1; i <= n; i++) {
        w[i] = int64_t(rng() % 20001) - 10000;
        if (mode == 0) {
            for (int j = 0; j < 5 && i < n; j++)
                e.push_back({i, i + 1 + int64_t(rng() % (n - i))});
        } else if (mode == 1) {
            w[i] = i <= n / 2 ? abs(w[i]) : -abs(w[i]);
            if (i <= n / 2)
                for (int j = 0; j < 6; j++)
                    e.push_back({i, n / 2 + 1 + int64_t(rng() % (n / 2))});
        } else {
            int b = (i - 1) / 100 * 100;
            e.push_back({i, b + 1 + i % 100});
            e.push_back({i, b + 1 + int64_t(rng() % 100)});
            if (i % 100 == 0 && i < n) e.push_back({i, i + 1});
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
