void run(int mode) {
    int n = mode == 1 ? 140000 : 36000, q = mode == 1 ? 125000 : 55000;
    vector<int> a(n + 1);
    for (auto& v : a) v = rng();
    vector<array<int, 3>> ops(q);
    for (auto& [x, y, z] : ops) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        z = rng();
    }
    auto test = [&](auto t) {
        for (int i = 2; i <= n; ++i) t.link(i, mode == 2 ? i - 1 : i / 2);
        watch.split();
        for (int i = 0; i < q; ++i) {
            auto [x, y, v] = ops[i];
            if (i % 3 == 0)
                t.set(x, v);
            else {
#if BASELINE
                if constexpr (is_same_v<decltype(t), LinkCutMin>)
                    consume(*t.path_min(x, y));
                else
                    consume(*t.path_xor(x, y));
#else
                consume(*t.query(x, y));
#endif
            }
        }
    };
    watch.start();
    if (mode == 2)
        test(LinkCutMin(a));
    else
        test(LinkCutXor(a));
}
