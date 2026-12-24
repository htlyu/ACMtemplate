void run(int mode) {
    int n = mode == 1 ? 200000 : 100000, k = mode == 2 ? n + 1 : 100;
    vector<int> a(n + 1);
    for (int& v : a) v = mode == 2 ? 1 : 1 + rng() % k;
    vector<array<int, 4>> ops(n);
    for (int i = 1; i <= n; ++i) {
        auto& [l, r, x, y] = ops[i - 1];
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        x = 1 + rng() % k;
        y = 1 + rng() % k;
        if (mode == 2) l = r = i, x = 1, y = i + 1;
    }
    watch.start();
    FrequencyForest<> f(n, false);
    vector<int> root(k + 1);
    for (int i = 1; i <= n; ++i) root[a[i]] = f.add(root[a[i]], i);
    watch.split();
    for (auto [l, r, x, y] : ops) {
        if (x == y) continue;
        auto [stay, move] = f.split(root[x], l, r);
        root[x] = stay;
        root[y] = f.merge(root[y], move);
    }
    vector<int> result(n + 1);
    for (int i = 1; i <= k; ++i)
        f.for_each(root[i], [&](int x, int count) {
            result[x] = i;
            consume(count);
        });
    consume(result);
}
