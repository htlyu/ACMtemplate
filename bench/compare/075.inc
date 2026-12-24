void run(int mode) {
    int n = mode == 1 ? 300000 : 100000;
    int m = mode == 1 ? 600000 : 350000;
    WeightedGraph g(n + 1);
    auto add = [&](int u, int v, int w, int i) {
        g[u].push_back({v, w, i});
        g[v].push_back({u, w, i});
    };
    for (int i = 1; i <= m; ++i) {
        if (mode == 2) {
            if (i < n)
                add(i, i + 1, i % 64 == 0 ? 1 : 0, i);
            else
                add(1, n, LLONG_MAX - i, i);
        } else {
            int u = i < n ? i : rng() % n + 1;
            int v = i < n ? i + 1 : rng() % n + 1;
            int w = rng() % (mode ? 1000000000 : 100);
            add(u, v, w, i);
        }
    }
    watch.start();
    auto p = dijkstra(g, 1);
    watch.stop();
    // 同权树不唯一，复核顺序、输入边与最短距离后对最优总权求校验。
    vector<char> seen(n + 1);
    i128 weight = 0;
    int last = 0;
    for (int u : p.order) {
        assert(!seen[u] && p.dist[u] >= last);
        last = p.dist[u];
        if (u != 1) {
            assert(seen[p.parent[u]]);
            bool found = false;
            for (auto [v, w, id] : g[u])
                if (id == p.edge[u] && v == p.parent[u]) {
                    assert((i128)p.dist[v] + w == p.dist[u]);
                    weight += w;
                    found = true;
                    break;
                }
            assert(found);
        }
        seen[u] = 1;
    }
    assert(ssize(p.order) == n);
    consume(p.dist);
    consume(weight);
}
