void run(int mode) {
    int q = 128, m = 16384;
    long double tick = 0x1p-112L;
    long double w = mode == 0 ? 0.875L : mode == 1 ? 0.99609375L : 1.L;
    watch.start();
    MinCostFlow<long double> f(2, 0);
    for (int i = q; i; --i) f.add_edge(1, 2, 1, tick * i);
    for (int i = 0; i < m; ++i) f.add_edge(1, 2, 1, w);
    watch.split();
    auto a = f.send(1, 2, q);
    watch.stop();
    assert(a && a->first == q && a->second == tick * q * (q + 1) / 2);
    for (int i = 1; i <= m + q; ++i) assert(f.flow(i) == (i <= q));
    consume(pair{a->first, i128(a->second / tick)});
}