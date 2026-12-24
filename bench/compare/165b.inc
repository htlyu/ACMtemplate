void run(int mode) {
    int n = 850000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        a[i] = mode == 0   ? (n - i) / 5
               : mode == 1 ? ((i / 32768) * 32768 - i % 32768)
                           : int64_t(rng());
    if (mode == 0) a[n] = LLONG_MAX;
    if (mode == 2)
        for (int i = 1; i <= n; i++) a[i] = i % 16 == 0 ? -(i / 128) : i / 128;
    watch.start();
    int cnt = count_inversions(a);
    watch.stop();
    assert(is_sorted(a.begin() + 1, a.end()));
    consume(a);
    consume(cnt);
}