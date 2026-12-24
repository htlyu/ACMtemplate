void run(int mode) {
    int n = 36000, m = mode == 1 ? 300000 : 100000, B = 16;
    vector<array<int, 5>> e(m);
    auto interval = [&](int& l, int& r) {
        int size = mode == 2 ? 2 * B : B + 1 + rng() % (B - 1);
        if (!mode) size = 1 + rng() % (3 * B);
        l = 1 + rng() % (n - size + 1);
        r = l + size - 1;
    };
    for (auto& [l, r, a, b, w] : e) {
        interval(l, r);
        interval(a, b);
        w = rng() % 1000000;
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
