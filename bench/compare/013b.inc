void run(int mode) {
    int n = mode == 1 ? 2000003 : mode ? 1LL << 20 : 200003;
    int q = mode == 1 ? 500000 : 250000;
    vector<int> a(n + 1), ks(q);
    int total = 0;
    for (int i = 1; i <= n; ++i) {
        a[i] = mode == 2 ? i == n : rng() % 13;
        total += a[i];
    }
    for (int& k : ks) k = mode == 2 ? rng() % 2 + 1 : rng() % (total + 2);
    watch.start();
    Fenwick f(n);
    for (int i = 1; i <= n; ++i) f.add(i, a[i]);
    watch.split();
    for (int k : ks) consume(f.lower_bound(k));
}
