void run(int mode) {
    int n = 262147, t = 24, d = sqrt(n);
    vector<vector<int>> a(t, vector<int>(n + 1));
    vector<int> k(t), ans(t);
    for (int j = 0; j < t; ++j) {
        k[j] = j % 3 == 0 ? n / 2 : j % 3 == 1 ? n / 20 : n * 17 / 20;
        for (int i = 0; i < n; ++i) {
            int z = rng(), h = (i + j * 11941) % n, v = min(h, n - h);
            if (mode == 0) {
                if (j % 4 == 0) z = z < 0 ? LLONG_MIN : LLONG_MAX;
                if (j % 4 == 1) z = u64(z) % 100 ? 0 : z;
                if (j % 4 == 2) z = z % 8;
                if (j % 4 == 3) z = u64(z) % 100 < 92 ? 42 : -42;
            } else if (mode == 1) {
                if (j % 4 == 0) z = v;
                if (j % 4 == 1) z = -v;
                if (j % 4 == 2) z = min(v, n / 3);
                if (j % 4 == 3) z = i % 127;
            } else {
                if (j % 4 == 0 && (i % d == 0 || i % d == d / 2)) z = LLONG_MIN;
                if (j % 4 == 1 && abs(i - k[j]) < 8192) z = LLONG_MAX;
                if (j % 4 == 2) z = i < 8 ? 1ULL << (i * 8 + 7) : u64(z) % 128;
                if (j % 4 == 3) z = i % 2 ? u64(z) << 56 : u64(z) >> 56;
            }
            a[j][i + 1] = z;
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
