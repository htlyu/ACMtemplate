void run(int mode) {
    int n = 400000;
    vector<int> k(n);
    for (auto& x : k) x = rng() % (2 * n);
    if (mode == 1) ranges::sort(k);
    watch.start();
    LowerHull h;
    auto reserve = [&](auto& x) {
        if constexpr (requires { x.h.reserve(n); }) x.h.reserve(n);
    };
    reserve(h);
    for (int i = 0; i < n; i++) h.add(i, i128(i) * i);
    watch.split();
    if (mode)
        for (int v : k) consume(h.query_increasing(mode == 2 ? n : v));
    else
        for (int v : k) consume(h.query(v));
    watch.stop();
}
