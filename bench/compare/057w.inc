void run(int mode) {
    int n = mode == 0   ? 12000
            : mode == 1 ? 15000
                        : 11000,
        d = mode == 0   ? 2
            : mode == 1 ? 7
                        : 15;
    vector a(n + 1, vector<int>(d + 1));
    for (int i = 1; i <= n; ++i)
        for (int& x : a[i]) x = mode == 0 ? i : mode == 1 ? 7 : (int)rng();
    watch.start();
    auto s = [](const auto& input) {
        if constexpr (requires { strict_dominance(input, true); })
            return strict_dominance(input, true);
        else
            return strict_dominance(input);
    }(a);
    watch.split();
    auto output = [](const auto& row) {
        if constexpr (requires { row.expand(); })
            consume(row.expand());
        else
            consume(row.w);
    };
    for (int i = 1; i <= n; i++) output(s[i]);
}
