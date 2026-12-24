void run(int mode) {
    int n = mode == 0 ? 90000 : mode == 1 ? 250000 : 180000;
    int q = mode == 0 ? 160000 : mode == 1 ? 400000 : 320000;
    vector<int> a(n + 1);
    for (auto& x : a) x = rng() % 1000000001;
    vector<array<int, 2>> e;
    for (int i = 2; i <= n;) {
        int p = mode == 0 ? rng() % (i - 1) + 1 : mode == 1 ? i / 2 : 1;
        int j = mode == 0 ? min(n, i + int64_t(rng() % 5)) : mode == 1 ? i : n;
        e.push_back({p, i});
        for (int k = i; k < j; ++k) e.push_back({k, k + 1});
        if (i != j) e.push_back({j, p});
        i = j + 1;
    }
    if (mode != 2) shuffle(e.begin(), e.end(), rng);
    vector<array<int, 3>> ops(q);
    for (auto& [op, u, v] : ops) {
        op = rng() % (mode == 2 ? 4 : 5);
        u = rng() % n + 1;
        v = op >= (mode == 2 ? 2 : 1) ? rng() % n + 1 : rng() % 1000000001;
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
        if (op < (mode == 2 ? 2 : 1))
            p.set(u, v);
        else if (op == 2)
            consume(p.mandatory(u, v));
        else
            consume(p.minimum(u, v));
    }
    watch.stop();
}
