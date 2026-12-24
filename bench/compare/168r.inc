void run(int mode) {
    // 40 项保持与不合并等和的候选可比。
    vector<int> a(41);
    int limit = 0;
    if (mode == 0) {
        for (int i = 1; i <= 20; ++i) {
            int x = 1 + (rng() >> 2);
            a[2 * i - 1] = x;
            a[2 * i] = -x;
        }
    } else if (mode == 1) {
        for (int i = 1; i <= 40; ++i) a[i] = (i & 1) ? LLONG_MIN + i : LLONG_MAX - i;
        limit = -5;
    } else {
        for (int i = 1; i <= 40; ++i) a[i] = i < 20 ? i * i : (rng() >> 1) | (1LL << 56);
        limit = 110;
    }
    watch.start();
    int ans = count_subsets_leq(a, limit);
    watch.stop();
    consume(ans);
}
