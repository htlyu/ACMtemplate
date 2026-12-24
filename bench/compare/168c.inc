void run(int mode) {
    int n = mode == 0 ? 41 : mode == 1 ? 36 : 38;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        if (!mode)
            a[i] = (rng() % (1LL << 40)) - (1LL << 39);
        else if (mode == 1)
            a[i] = (1LL << i);
        else
            a[i] = rng() % 2 ? LLONG_MAX : LLONG_MIN;
    }
    int limit = mode == 0 ? 0 : mode == 1 ? (1LL << 19) + 22 : -31;
    watch.start();
    int ans = count_subsets_leq(a, limit);
    watch.stop();
    if (mode == 1) assert(ans == (limit / 2 + 1));
    consume(ans);
}