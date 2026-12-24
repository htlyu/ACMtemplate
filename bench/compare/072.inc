void run(int mode) {
    int n = mode == 0 ? 90000 : mode == 1 ? 230000 : 300000;
    vector<vector<int>> g(n + 1);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1LL);
    if (mode == 2) {
        for (int i = 1; i < n; ++i) g[i] = {i + 1, i + 1, i + 1};
    } else {
        shuffle(p.begin(), p.end(), rng);
        int m = mode == 0 ? 260000 : 850000;
        while (m--) {
            int i = rng() % n, j = rng() % n;
            if (i == j) j = (j + 1) % n;
            if (i > j) swap(i, j);
            g[p[i]].push_back(p[j]);
        }
    }
    using Order = TopologicalOrder;
    watch.start();
    auto a = topological_sort(g);
    auto b = topological_sort(g, Order::Smallest);
    auto c = topological_sort(g, Order::Largest);
    auto d = topological_sort(g, Order::Early);
    watch.stop();
    // Any 可按任意规则打破平局，逐顶点和逐边验证合法性。
    assert(a && ssize(*a) == n && b && c && d);
    vector<int> pos(n + 1);
    for (int i = 0; i < n; ++i) {
        int u = (*a)[i];
        assert(1 <= u && u <= n && !pos[u]);
        pos[u] = i + 1;
    }
    for (int u = 1; u <= n; ++u)
        for (int v : g[u]) assert(pos[u] < pos[v]);
    consume(a->size());
    consume(*b);
    consume(*c);
    consume(*d);
}
