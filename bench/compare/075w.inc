
void run(int mode) {
    int n = mode == 1 ? 300000 : 100000, m = mode == 1 ? 600000 : 350000;
    vector<array<int, 3>> edges;
    for (int i = 1; i <= m; ++i) {
        int u = i < n ? i : 1 + rng() % n;
        int v = i < n ? i + 1 : 1 + rng() % n;
        if (mode == 2 && i >= n) u = 1, v = n;
        int w = mode == 2 ? (i < n ? i % 64 == 0 : LLONG_MAX - i)
                          : rng() % (mode ? 1000000000 : 100);
        edges.push_back({u, v, w});
    }
    watch.start();
    auto g = weighted_graph(n, edges, true);
    watch.split();
    auto p = dijkstra(g, 1);
    watch.stop();
    consume(p.dist);
    i128 cost = 0;
    vector<char> seen(n + 1);
    for (int v : p.order) {
        assert(!seen[v]);
        if (v != 1) {
            auto [x, y, w] = edges[p.edge[v] - 1];
            if (y != v) swap(x, y);
            assert(y == v && seen[x] && x == p.parent[v] &&
                   (i128)p.dist[x] + w == p.dist[v]);
            cost += w;
        }
        seen[v] = true;
    }
    assert(ssize(p.order) == n);
    consume(cost);
}