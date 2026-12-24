void run(int mode) {
    int n = mode == 0 ? 34 : mode == 1 ? 40 : 38;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0   ? int64_t(rng() % (1ULL << 40)) - (1LL << 39)
               : mode == 1 ? int64_t(rng())
                           : int64_t(rng() % 29) - 14;
    int limit = mode == 1 ? int64_t(rng()) : 0;
    watch.start();
    int ans = count_subsets_leq(a, limit);
    watch.stop();
    consume(ans);
}
