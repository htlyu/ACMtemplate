void run(int mode) {
    int n = 6000;
    vector<array<int, 3>> e;
    int p = mode == 0 ? 50 : mode == 1 ? n / 3 : n / 2;
    for (int i = 1; i < p; ++i) e.push_back({i, i + 1, -1});
    for (int i = n - 1; i >= p; --i) e.push_back({i, i + 1, -1});
    watch.start();
    auto a = bellman_ford(n, e, 1);
    watch.stop();
    consume(a);
}
