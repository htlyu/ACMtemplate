void run(int mode) {
    int n = mode == 0 ? 100000 : 200000;
    vector<int> a(n + 1), pool(n / 3);
    for (int& x : pool) x = (int)rng();
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0   ? pool[rng() % pool.size()]
               : mode == 1 ? (int)rng()
                           : i % (n / 2);
    watch.start();
    consume(unique_subarrays(a));
}
