void run(int mode) {
    int q = 128, m = 12000;
    long double tick = mode == 0 ? 0x1p-94L : 0x1p-116L;
    watch.start();
    MinCostFlow<long double> f(3, 0);
    for (int i = q; i; --i) f.add_edge(1, 2, 1, tick * i);
    for (int i = 0; i < m; ++i) f.add_edge(1, 2, 1, 1);
    if (mode == 0) f.add_edge(1, 2, LLONG_MAX, (q + 1) * tick);
    int e = f.add_edge(2, 3, q, 0);
    watch.split();
    auto a = f.send(1, 3, mode == 1 ? q : LLONG_MAX);
    watch.stop();
    assert(a && a->first == q && a->second == tick * q * (q + 1) / 2);
    for (int i = 1; i < e; ++i) assert(f.flow(i) == (i <= q));
    assert(f.flow(e) == q);
    consume(pair{a->first, i128(a->second / tick)});
}
