void run(int mode) {
    vector<int> a{LLONG_MAX};
    int n = mode == 1 ? 800 : 524288;
    if (!mode) {
        for (int k = 1; k <= 62; ++k) a.push_back(1LL << k);
        a.push_back(LLONG_MIN);
        for (int i = 0; i < n; ++i) a.push_back(i % 2);
    } else if (mode == 1) {
        // 逐块升序，每块只由相邻两值交替，足以耗尽局部插排预算。
        for (int j = 0; j < n / 2; ++j)
            for (int i = 0; i < 2 * n; ++i) a.push_back(2 * j + i % 2);
    } else {
        for (int i = 0; i < n; ++i)
            a.push_back(i % 512 ? int64_t(rng() % 65536)
                                : (i / 512 & 1 ? LLONG_MIN : LLONG_MAX));
        for (int k = 16; k < 63; ++k) a.push_back(1LL << k);
    }
    watch.start();
    int ans = count_inversions(a);
    watch.stop();
    assert(a[0] == LLONG_MAX && is_sorted(a.begin() + 1, a.end()));
    if (!mode) assert(ans == 62 * (n + 1) + n / 2 * (n / 2 - 1) / 2);
    if (mode == 1) assert(ans == n / 2 * n * (n - 1) / 2);
    consume(a);
    consume(ans);
}
