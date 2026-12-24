void run(int mode) {
    int n = mode == 0 ? 470000 : mode == 1 ? 1400000 : 1200000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? int64_t(rng() % 8) : mode == 1 ? -i : 5;
    watch.start();
    auto result = count_inversions(a);
    watch.stop();
    assert(is_sorted(a.begin() + 1, a.end()));
    if (mode) assert(result == (mode == 1 ? n * (n - 1) / 2 : 0));
    consume(a);
    consume(result);
}
