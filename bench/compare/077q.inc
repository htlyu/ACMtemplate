void run(int mode) {
    int n = mode == 1 ? 420000 : 160000;
    WeightedGraph g(n + 1);
    for (int i = 1; i <= 3; i++) g[i].push_back({i % 3 + 1, i == 1 ? -1 : 0});
    if (mode == 2)
        for (int i = 4; i < n; i++) g[i].push_back({i + 1, 0});
    watch.start();
    auto a = spfa(g, mode == 2 ? 0 : 1);
    watch.stop();
    consume(a);
}