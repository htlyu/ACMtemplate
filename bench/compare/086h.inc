void run(int mode) {
    int n = mode == 0 ? 120000 : mode == 1 ? 195000 : 140001;
    int q = mode == 0 ? 150000 : mode == 1 ? 300000 : 240000;
    vector<int> a(n + 1);
    for (int& x : a) x = rng();
    vector<array<int, 2>> e;
    for (int i = 2; i <= n; ++i) {
        if (!mode) {
            e.push_back({i - 1, i});
            for (int k = 0; k < 4; ++k) e.push_back({i, int64_t(rng() % n + 1)});
        } else if (mode == 1) {
            if (i % 5 == 1) continue;
            e.push_back({i, i - 1});
            e.push_back({i, i});
            if (i % 5 == 2) e.push_back({i - 1, i});
            if (i % 5 == 4) e.push_back({i - 2, i});
        } else if (i % 2 == 0) {
            int p = i == 2 ? 1 : i - 2;
            e.push_back({p, i});
            e.push_back({i, i + 1});
            e.push_back({i + 1, p});
        }
    }
    if (mode != 2) shuffle(e.begin(), e.end(), rng);
    vector<array<int, 3>> ops(q);
    for (auto& [op, u, v] : ops) {
        op = rng() % 8;
        u = rng() % n + 1;
        if (!op)
            v = rng();
        else if (mode == 1 && (op & 1))
            v = (u - 1) / 5 * 5 + rng() % 5 + 1;
        else
            v = rng() % n + 1;
    }
    watch.start();
    auto p = [&](const auto& e) {
        if constexpr (requires { BlockCutPaths(a, e); })
            return BlockCutPaths(a, e);
        else
            return BlockCutPaths(a, Lowlink(n, e));
    }(e);
    watch.split();
    for (auto [op, u, v] : ops) {
        if (!op)
            p.set(u, v);
        else if (op < 4)
            consume(p.mandatory(u, v));
        else
            consume(p.minimum(u, v));
    }
    watch.stop();
}
