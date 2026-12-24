void run(int mode) {
    int n = mode == 0 ? 65000 : 200000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? 1 + rng() % 2048 : mode == 1 ? 1 + rng() % n : 1;
    watch.start();
    consume(unique_subarrays(a));
}
