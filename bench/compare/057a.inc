void run(int mode) {
    int n = mode == 0 ? 12000 : mode == 1 ? 14999 : 16387;
    int d = mode == 0 ? 3 : mode == 1 ? 7 : 8;
    vector a(n + 1, vector<int>(d + 1));
    vector<int> order(n);
    iota(order.begin(), order.end(), 0LL);
    ranges::shuffle(order, rng);
    for (int i = 1; i <= n; i++) {
        int x = order[i - 1];
        for (int j = 1; j <= d; j++) {
            if (mode == 0) a[i][j] = j * x - 17 * j;
            if (mode == 1) a[i][j] = (x / 211) * 211 + rng() % 211;
            if (mode == 2) a[i][j] = j == 1 ? x : j == 2 ? -x : (int)rng();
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
