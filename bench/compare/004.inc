void run(int mode) {
    int n = mode == 1 ? 5000000 : 1200000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = mode == 2 ? i : (int)rng();
    watch.start();
    consume(next_greater(a));
}
