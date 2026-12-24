void run(int mode) {
    int n = 100000, k = mode == 0 ? 2 : mode == 1 ? 3 : 10;
    vector<int> a(n + 1);
    int cur = 0;
    for (int i = 1; i <= n; i++) {
        if (mode == 0)
            a[i] = (i - 1) / 2;
        else if (mode == 1)
            a[i] = i <= n * 2 / 5 ? 0 : 1;
        else {
            if (rng() % 23 == 1) cur = (cur + 1) % 1000;
            a[i] = cur;
        }
    }
    watch.start();
    auto ans = min_equal_pairs(a, k);
    watch.stop();
    consume(ans);
}