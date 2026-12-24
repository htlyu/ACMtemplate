void run(int mode) {
    int n = mode == 0 ? 13000 : mode == 1 ? 13502 : 80002;
    vector<int> w(n + 1);
    for (int i = 1; i <= n; ++i) w[i] = 1 + rng() % 1000;
    vector<array<int, 2>> e;
    if (!mode) {
        for (int i = 1; i < n; ++i) e.push_back({i, i + 1});
        while (ssize(e) < 80000) {
            int u = 2 + rng() % (n - 2), v = 1 + rng() % n;
            e.push_back({u, v});
        }
    } else if (mode == 1) {
        int k = 2700;
        for (int i = 0; i < k; ++i) {
            e.push_back({1, i + 2});
            e.push_back({n, n - 1 - i});
        }
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < k; ++j)
                for (int r = 0; r < 5; ++r) {
                    int x = 2 + i * k + j, y = 2 + (i + 1) * k + rng() % k;
                    e.push_back({x, y});
                }
    } else
        for (int u = 2; u < n; ++u) {
            e.push_back({1, u});
            e.push_back({u, n});
            if (u % 4 == 0) e.push_back({u, 1});
        }
    watch.start();
    auto f = vertex_cut(w, e, 1, n);
    watch.stop();
    assert(f);
    vector<int> parent(n + 1), gone(n + 1);
    iota(parent.begin(), parent.end(), 0LL);
    int sum = 0;
    for (int v : f->second) {
        assert(v > 1 && v < n && !gone[v]);
        gone[v] = 1;
        sum += w[v];
    }
    auto root = [&](int u) {
        while (parent[u] != u) u = parent[u] = parent[parent[u]];
        return u;
    };
    for (auto [u, v] : e)
        if (!gone[u] && !gone[v]) parent[root(u)] = root(v);
    assert(root(1) != root(n) && f->first == sum);
    consume(f->first);
}
