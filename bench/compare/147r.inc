void run(int mode) {
    constexpr int n = 200000;
    int fee = mode == 0 ? 310013 : mode == 1 ? 1000000000000LL : 1;
    vector<vector<int>> input(4, vector<int>(n));
    for (auto& a : input) {
        int h = 0;
        for (auto& x : a) x = h += 1 + rng() % 5;
    }
    vector<pair<vector<int>, vector<int>>> results;
    results.reserve(input.size());
    watch.start();
    for (auto& a : input)
        results.push_back(monotone_dp(n - 1, [&](int j, int i) {
            int d = a[i] - a[j];
            return d * d + fee;
        }));
    watch.stop();
    for (int k = 0; k < ssize(input); k++) {
        auto& [f, p] = results[k];
        auto& a = input[k];
        for (int i = 1; i < n; i++) {
            assert(p[i] >= 0 && p[i] < i);
            int j = p[i], d = a[i] - a[j];
            assert(f[i] == f[j] + d * d + fee);
            if (mode == 1) assert(j == 0);
            if (mode == 2) assert(j == i - 1);
        }
        consume(results[k]);
    }
}
