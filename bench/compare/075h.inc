void run(int mode) {
    int len = mode == 1 ? 120000 : 50000;
    int stairs = mode == 0 ? 16 : mode == 1 ? 60 : 44;
    int n = len + stairs + 1;
    WeightedGraph g(n + 1);
    int id = 0;
    auto add = [&](int v, int d) { g[1].push_back({v, d, ++id}); };
    int target = (1LL << 62) - 1;
    // 每级台阶把共享高前缀的目标一同降一桶。
    for (int i = 0; i < stairs; ++i) add(2 + i, target - (1LL << (61 - i)) + 1);
    for (int i = 0; i < len; ++i)
        add(mode == 2 ? n : stairs + 2 + i, target + (mode == 2 ? len - i - 65536 : 0));
    watch.start();
    auto p = dijkstra(g, 1);
    watch.stop();
    consume(p.dist);
    consume(p.parent);
    consume(p.edge);
    vector<char> seen(n + 1);
    int last = 0;
    for (int u : p.order) {
        assert(1 <= u && u <= n && !seen[u] && p.dist[u] >= last);
        seen[u] = 1;
        last = p.dist[u];
    }
    assert(ssize(p.order) == (mode == 2 ? stairs + 2 : n));
}
