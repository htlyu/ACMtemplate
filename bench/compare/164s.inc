void run(int mode) {
    int n = 234587, t = 24;
    vector<vector<int>> a(t, vector<int>(n + 1));
    vector<int> k(t), ans(t);
    for (int j = 0; j < t; ++j) {
        k[j] = j % 4 == 0   ? n / 2
               : j % 4 == 1 ? n / 100
               : j % 4 == 2 ? n * 97 / 100
                            : 1 + rng() % n;
        for (int i = 1; i <= n; ++i) {
            u64 bits = rng();
            if (mode == 0) {
                int x = bits % 500000;
                a[j][i] = x * x * x;
            } else if (mode == 1) {
                int e = bits % 63;
                a[j][i] = (bits & 128 ? -1 : 1) * int64_t((bits >> 1) >> e);
            } else {
                int x = int64_t(bits) % 100000000;
                if (bits % 1009 == 0) x = LLONG_MAX;
                if (bits % 1031 == 0) x = LLONG_MIN;
                a[j][i] = x;
            }
        }
    }
    watch.start();
    for (int j = 0; j < t; ++j) ans[j] = kth_smallest(a[j], 1, n, k[j]).value();
    watch.stop();
    for (int j = 0; j < t; ++j) {
        assert(a[j][k[j]] == ans[j]);
        for (int i = 1; i <= n; ++i)
            assert(i < k[j] ? a[j][i] <= ans[j] : a[j][i] >= ans[j]);
    }
    consume(ans);
}