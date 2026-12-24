void run(int mode) {
    int n = mode == 1 ? 120000 : mode == 2 ? 6200 : 35000;
    int m = mode == 1 ? 530000 : mode == 2 ? n - 1 : 165000;
    int s = mode == 1 ? 0 : 1;
    vector<int> p(n + 1);
    for (int& x : p) x = (int)(rng() % 100000) - 50000;
    vector<array<int, 3>> e;
    e.reserve(m);
    for (int i = 1; i <= m; ++i) {
        int u = i < n ? i : rng() % n + 1;
        int v = i < n ? i + 1 : rng() % n + 1;
        int w = mode == 2 ? -1 : (int)(rng() % 1000) + p[v] - p[u];
        e.push_back({u, v, w});
    }
    if (mode == 2)
        ranges::reverse(e);
    else
        shuffle(e.begin(), e.end(), rng);
    watch.start();
    auto a = bellman_ford(n, e, s);
    watch.stop();
    consume(a);
}
