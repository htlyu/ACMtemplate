void run(int mode) {
    int n = mode == 2 ? 33000 : 95000, m = mode == 2 ? 30000 : 90000;
    vector<int> a(n + 1);
    vector<array<int, 4>> ops(m);
    if (mode == 2)
        for (int i = 0; i < 63; ++i) a[i + 1] = 1LL << i;
    else
        for (auto& x : a) x = (int)rng();
    for (auto& [c, l, r, k] : ops) {
        l = 1 + rng() % n;
        if (mode == 1 && rng() % 20) {
            c = 'C';
            r = (int)rng();
        } else {
            c = 'Q';
            r = 1 + rng() % n;
            if (l > r) swap(l, r);
            k = 1 + rng() % (r - l + 1);
        }
    }
    watch.start();
    consume(parallel_kth(a, ops));
}
