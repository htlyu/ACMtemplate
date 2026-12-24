void run(int mode) {
    int q = 128, m = 12000;
    long double tick = mode == 1 ? 0x1p-90L : 0x1p-110L;
    watch.start();
    MinCostFlow<long double> f(2, 0);
    for (int i = q; i; --i) f.add_edge(1, 2, 1, tick * i);
    if (mode == 2) {
        for (int i = 0; i < m; ++i) f.add_edge(1, 2, 1, 0.875L);
    } else {
        f.add_edge(1, 2, 1, 1);
        if (mode == 1) f.add_edge(1, 2, LLONG_MAX, (q + 1) * tick);
        for (int i = 0; i < m; ++i) f.add_edge(1, 1, 1, 0);
    }
    watch.split();
    auto a = f.send(1, 2, q);
    watch.stop();
    assert(a && a->first == q && a->second == tick * q * (q + 1) / 2);
    int edges = q + m + (mode == 2 ? 0 : mode + 1);
    for (int i = 1; i <= edges; ++i) assert(f.flow(i) == (i <= q));
    consume(pair{a->first, i128(a->second / tick)});
}
