void run(int mode) {
    int n = mode == 0 ? 12997 : mode == 1 ? 10007 : 10873;
    int d = mode == 2 ? 4 : 2;
    vector a(n + 1, vector<int>(d + 1));
    vector<int> order(n);
    iota(order.begin(), order.end(), 0LL);
    ranges::shuffle(order, rng);
    for (int i = 1; i <= n; i++) {
        int x = order[i - 1];
        a[i][1] = x;
        for (int j = 2; j <= d; j++) {
            if (mode == 0) a[i][j] = x ? x : n;
            if (mode == 1) a[i][j] = int64_t(rng());
            if (mode == 2) a[i][j] = x % 239 ? x : x + n;
        }
    }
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
