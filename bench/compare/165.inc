void run(int mode) {
    int n = mode == 0 ? 260000 : mode == 1 ? 1200000 : 1100000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? int64_t(rng() % 100000) : mode == 1 ? int64_t(rng()) : i / 4;
    if (mode == 2)
        for (int i = 1009; i < n; i += 1009) swap(a[i], a[i - 9]);
    watch.start();
    auto count = count_inversions(a);
    watch.stop();
    assert(is_sorted(a.begin() + 1, a.end()));
    consume(a);
    consume(count);
}
