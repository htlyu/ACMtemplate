void run(int mode) {
    int n = mode == 0 ? 38000 : mode == 1 ? 105000 : 760;
    int m = mode == 0 ? 90000 : mode == 1 ? 230000 : n * (n - 1) / 2 - 1;
    RandomData gen(20261224);
    watch.start();
    auto e = gen.graph(n, m, mode != 0);
    watch.stop();
    assert(ssize(e) == m);
    consume(e);
    consume(gen.rng());
}
