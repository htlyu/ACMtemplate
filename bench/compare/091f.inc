void run(int mode) {
    int n = 80003, m = mode == 1 ? 360000 : 120000;
    vector<array<int, 5>> e(m);
    for (auto& [l, r, a, b, w] : e) {
        l = a = 1;
        r = b = n;
        if (mode == 0) {
            if (rng() & 1)
                r = l = 1 + rng() % n;
            else
                a = b = 1 + rng() % n;
        }
        if (mode == 2) {
            l = 1 + rng() % n;
            b = 1 + rng() % n;
        }
        w = rng() % 100000;
    }
    watch.start();
    SegmentGraph h(n);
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
