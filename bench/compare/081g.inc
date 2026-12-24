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
    int q = mode == 0 ? 15013 : mode == 1 ? 491520 : 50021;
    vector<int> a{q};
    if (!mode)
        for (int i = 72; i >= 1; --i) a.push_back(q * i + 1);
    if (mode == 1)
        for (int i = 1; i <= 12; ++i) a.push_back(q + i * 4096);
    if (mode == 2)
        for (int i = 0; i < 12; ++i) a.push_back(LLONG_MAX - 100000 * i);
    watch.start();
    ResiduePaths p(a);
    watch.split();
    for (int i = 0; i < 32; ++i) {
        int l = i ? LLONG_MAX - i * 1000000000 : LLONG_MIN;
        consume(i128(p.count(l, LLONG_MAX - i)));
    }
    watch.stop();
    verify_residues(p);
}
