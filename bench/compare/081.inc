template <class R> void verify_residues(const R& p) {
    auto check = [](i128 d) { consume(d >= (i128(1) << 120) ? i128(-1) : d); };
    if constexpr (requires { p.dist; })
        for (i128 x : p.dist) check(x);
    else if constexpr (requires { p.q; })
        for (int i = 0; i < p.q; ++i) check(p.minimum(i));
    else
        for (int i = 0; i < ssize(p.level); ++i) check(p.minimum(i));
}
void run(int mode) {
    int q = mode == 1 ? 350003 : mode == 2 ? 180000 : 50021;
    vector<int> a{q};
    for (int i = 1; i <= 11; ++i) {
        if (mode == 2)
            a.push_back(q + 30 * (12 - i));
        else
            a.push_back(q + 1 + rng() % (500000 - q));
    }
    if (mode == 2) a.back() = LLONG_MAX - 7;
    vector<pair<int, int>> queries;
    int times = mode == 1 ? 8 : 32;
    for (int t = 0; t < times; ++t) {
        int l = rng() % 100000000000LL;
        int r = l + rng() % 900000000000LL;
        if (t == 0) l = LLONG_MIN, r = LLONG_MAX;
        queries.push_back({l, r});
    }
    watch.start();
    ResiduePaths p(a);
    watch.split();
    for (auto [l, r] : queries) consume(i128(p.count(l, r)));
    watch.stop();
    verify_residues(p);
}
