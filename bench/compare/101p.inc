void run(int mode) {
    int n = mode == 0 ? 16000 : mode == 1 ? 220001 : 2001;
    int copies = mode == 0 ? 4 : mode == 1 ? 1 : 243;
    int q = mode == 0 ? 5 : 1;
    vector<int> p(n + 1);
    for (int& x : p) x = rng() % 200001 - 100000;
    watch.start();
    MinCostFlow<long double> f(n, 0);
    for (int u = 1; u < n; ++u)
        for (int j = 0; j < copies; ++j) {
            int v = mode == 0 && j ? min(n, u + 1 + j) : u + 1;
            int w = p[v] - p[u] + j;
            f.add_edge(u, v, q, w / 8.L);
        }
    watch.split();
    auto a = f.send(1, n, q);
    watch.stop();
    assert(a && a->first == q && (a->second * 8) == q * (p[n] - p[1]));
    for (int i = 0; i < (n - 1) * copies; ++i)
        assert(f.flow(i + 1) == (i % copies ? 0 : q));
    consume(pair{a->first, i128((a->second * 8))});
}