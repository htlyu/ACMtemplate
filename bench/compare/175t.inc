void run(int mode) {
    int n = mode == 0 ? 230000 : mode == 1 ? 810000 : 390000;
    int l = mode == 0 ? -1000 : mode == 1 ? LLONG_MIN : 1;
    int r = mode == 0 ? 1000 : mode == 1 ? LLONG_MAX : 1;
    RandomData gen(20261224);
    watch.start();
    auto a = gen.sequence(n, l, r);
    auto e = gen.tree(n);
    auto w = gen.weighted(e, l, r);
    watch.stop();
    consume(a);
    consume(e);
    consume(w);
    consume(gen.rng());
}
