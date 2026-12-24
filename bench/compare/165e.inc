void run(int mode) {
    int n = mode == 1 ? 800000 : 600000;
    vector<int> a(n + 1);
    a[0] = LLONG_MIN;
    for (int i = 1; i <= n; ++i) {
        a[i] = mode == 0   ? (int)(rng() % 17) - 8
               : mode == 1 ? (LLONG_MAX - 16384) + (int)(rng() % 16384)
                           : -i / 11;
    }
    if (mode == 0) a[1] = LLONG_MAX;
    if (mode == 1) a[n / 2] = LLONG_MIN;
    watch.start();
    auto count = count_inversions(a);
    watch.stop();
    assert(is_sorted(a.begin() + 1, a.end()) && a[0] == LLONG_MIN);
    consume(a);
    consume(count);
}
