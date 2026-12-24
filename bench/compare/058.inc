void run(int mode) {
    int n = mode ? 100000 : 40000, m = mode ? 100000 : 50000;
    vector<int> a(n + 1);
    vector<array<int, 4>> ops(m);
    auto value = [&]() -> int {
        return mode == 2   ? (int)(rng() % 9) - 4
               : mode == 1 ? (int)rng()
                           : (int)(rng() % 1000000000);
    };
    for (auto& x : a) x = value();
    for (auto& [c, l, r, k] : ops) {
        l = 1 + rng() % n;
        if (rng() % 2) {
            c = 'C';
            r = value();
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
