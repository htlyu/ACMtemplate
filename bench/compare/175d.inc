void run(int mode) {
    int n = mode == 2 ? 850 : 940, total = n * (n - 1) / 2;
    int m = mode == 2 ? total : total / 4 + mode;
    RandomData gen(20261224);
    watch.start();
    auto e = gen.graph(n, m, true);
    watch.stop();
    assert(ssize(e) == m);
    consume(e);
    consume(gen.rng());
}
