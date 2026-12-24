void run(int mode) {
    int n = mode == 0 ? 295000 : mode == 1 ? 510000 : 370000;
    vector<array<int, 3>> eq(n);
    vector<optional<PositiveSolutions>> sol(n);
    for (int i = 0; i < n; i++) {
        int a = 1 + rng() % LLONG_MAX, b = 1 + rng() % LLONG_MAX, c = int64_t(rng());
        if (mode == 0) {
            a = a % 100000 + 1;
            b = b % 100000 + 1;
            u64 u = rng();
            u64 v = rng();
            c = a * (u % 1000) + b * (v % 1000);
        }
        if (mode == 2) {
            a = i % 2 ? 1 : LLONG_MAX;
            b = i % 3 ? LLONG_MAX : 1;
            c = i % 4 == 0 ? LLONG_MIN : i % 4 == 1 ? 0 : LLONG_MAX;
        }
        eq[i] = {a, b, c};
    }
    watch.start();
    for (int i = 0; i < n; i++) sol[i] = positive_solutions(eq[i][0], eq[i][1], eq[i][2]);
    watch.stop();
    for (auto& z : sol) {
        consume(bool(z));
        if (z) {
            auto [k, x, y, u, v] = *z;
            consume(tuple{k, x, y, u, v});
        }
    }
}
