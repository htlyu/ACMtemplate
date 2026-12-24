void run(int mode) {
    int n = mode == 1 ? 65535 : 80000, q = 90000;
    vector<int> a(n + 1);
    if (mode == 1) {
        for (int i = 0; i < 63; ++i) {
            int d = (i & 1) ? -1 - i / 2 : i / 2;
            a[n / 2 + 1 + d] = 1LL << i;
        }
    } else
        for (auto& x : a) x = int64_t(rng());
    vector<int> cur = a;
    vector<array<int, 4>> ops;
    ops.reserve(q);
    for (int i = 0; i < q; ++i) {
        int x = 1 + rng() % n;
        if (mode == 0 && rng() % 5 < 3) {
            x = 1 + rng() % 32;
            int y = rng() % 3 ? int64_t(rng()) : cur[x];
            cur[x] = y;
            ops.push_back({'C', x, y, 0});
        } else if (mode == 2 && (i * 5 >= 4 * q || rng() % 10 < 8)) {
            int y = rng() % 10 ? cur[x] : int64_t(rng());
            cur[x] = y;
            ops.push_back({'C', x, y, 0});
        } else {
            int y = 1 + rng() % n;
            if (x > y) swap(x, y);
            ops.push_back({'Q', x, y, 1 + int64_t(rng() % (y - x + 1))});
        }
    }
    watch.start();
    consume(parallel_kth(a, ops));
}
