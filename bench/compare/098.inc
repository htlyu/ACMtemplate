void run(int mode) {
    int n = mode == 0 ? 13000 : mode == 1 ? 28002 : 90000;
    vector<array<int, 4>> edges;
    if (mode == 0) {
        for (int i = 0; i < 32500; ++i) {
            int u = 1 + rng() % n, v = 1 + rng() % n, k = 1 + rng() % 100;
            edges.push_back({u, v, k, k + 100});
            edges.push_back({v, u, 0, k + 200});
        }
    } else if (mode == 1) {
        for (int i = 2; i < n; ++i) {
            int a = i % 2 ? 1 : n, b = n + 1 - a, k = 1 + rng() % 20;
            edges.push_back({a, i, k, k + 100});
            edges.push_back({i, b, k, k + 100});
            if (i % 4 == 0) edges.push_back({i, i - 1, 0, k});
        }
    } else
        for (int i = 1; i <= n; ++i) {
            int v = i % n + 1, k = 1 + rng() % 16;
            edges.push_back({i, v, k, k});
            edges.push_back({v, i, k, k});
            edges.push_back({i, i, 0, k});
        }
    watch.start();
    BoundedFlow f(n);
    for (auto [u, v, l, h] : edges) f.add_edge(u, v, l, h);
    watch.split();
    auto a = mode == 0 ? f.circulation() : f.max_flow(1, n);
    auto b = mode == 1 ? f.min_flow(1, n) : optional<BoundedFlow::Result>{};
    watch.stop();
    auto check = [&](const auto& ans) {
        assert(ans && ssize(ans->flow) == ssize(edges) + 1);
        vector<i128> bal(n + 1);
        for (int i = 0; i < ssize(edges); ++i) {
            auto [u, v, lo, hi] = edges[i];
            int x = ans->flow[i + 1];
            assert(lo <= x && x <= hi);
            bal[u] += x;
            bal[v] -= x;
        }
        bal[1] -= ans->value;
        bal[n] += ans->value;
        for (i128 x : bal) assert(!x);
        consume(ans->value);
    };
    check(a);
    if (mode == 1) check(b);
}
