void run(int mode) {
    int n = mode == 0 ? 524288 : mode == 1 ? 900000 : 640000;
    vector<int> a(n + 1, LLONG_MIN);
    for (int i = 0; i < n; ++i)
        a[i + 1] = mode == 0   ? i % 2
                   : mode == 1 ? -1 - i % 2
                               : int64_t(rng() % (1LL << 20));
    for (int j = mode == 2 ? 20 : 1; j <= 62; ++j)
        a.push_back(mode == 1 ? -1 - (1LL << j) : 1LL << j);
    a.push_back(mode == 1 ? LLONG_MAX : LLONG_MIN);
    watch.start();
    int ans = count_inversions(a);
    watch.stop();
    assert(a[0] == LLONG_MIN && is_sorted(a.begin() + 1, a.end()));
    int k = n / 2;
    if (!mode) assert(ans == k * (k - 1) / 2 + n + 62);
    if (mode == 1) assert(ans == k * (k + 1) / 2 + 62 * n + 62 * 61 / 2);
    consume(ans);
    consume(a);
}
