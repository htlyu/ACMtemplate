void run(int mode) {
    int n = mode == 1 ? 45000 : 15000, m = mode == 1 ? 180000 : mode ? 310000 : 65000;
    vector<array<int, 5>> e(m);
    for (auto& [l, r, a, b, w] : e) {
        l = rng() % n + 1, r = rng() % n + 1, a = rng() % n + 1, b = rng() % n + 1,
        w = rng() % 1000000 + 1;
        if (l > r) swap(l, r);
        if (a > b) swap(a, b);
        if (!mode) {
            int kind = rng() % 5;
            if (kind <= 2) r = l;
            if (kind >= 2) b = a;
        }
        if (mode == 2) {
            int k = 1LL << (rng() % 11);
            l = (l - 1) / k * k + 1, r = min(n, l + k - 1);
            k = 1LL << (rng() % 11);
            a = (a - 1) / k * k + 1, b = min(n, a + k - 1);
            w %= 4;
        }
    }
    watch.start();
    SparseGraph h(n);
    watch.split();
    for (auto [l, r, a, b, w] : e) h.add(l, r, a, b, w);
    watch.stop();
    // 两版虚点与边的数量不同，额外用同一个堆校验原点最短路。
    vector<int> d(h.g.size(), graph_inf);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
    for (int i = 1; i <= n; ++i) q.emplace(d[i] = (i - 1) * 1000003, i);
    while (!q.empty()) {
        auto [x, u] = q.top();
        q.pop();
        if (x != d[u]) continue;
        for (auto [v, w, id] : h.g[u])
            if (x + w < d[v]) q.emplace(d[v] = x + w, v);
    }
    d.resize(n + 1);
    consume(d);
}
