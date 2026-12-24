void run(int mode) {
    int n = mode == 0 ? 215000 : mode == 1 ? 350000 : 142000;
    vector<pair<int, int>> nums(n);
    vector<Bezout> bez(n);
    for (int i = 0; i < n; i++) {
        int x = int64_t(rng()), y = int64_t(rng());
        if (mode == 0) x %= 1000000000, y %= 1000000000;
        if (mode == 2) {
            x = i % 3 == 0 ? LLONG_MIN : 7540113804746346429LL;
            y = i % 3 == 0 ? -1 : 4660046610375530309LL;
            if (i % 2) y = -y;
        }
        nums[i] = {x, y};
    }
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
    for (int i = 0; i < n; i++) bez[i] = exgcd(nums[i].first, nums[i].second);
    for (int i = 0; i < n; i++) sol[i] = positive_solutions(eq[i][0], eq[i][1], eq[i][2]);
    watch.stop();
    for (auto [g, x, y] : bez) consume(tuple{g, x, y});
    for (auto& z : sol) {
        consume(bool(z));
        if (z) {
            auto [k, x, y, u, v] = *z;
            consume(tuple{k, x, y, u, v});
        }
    }
}
