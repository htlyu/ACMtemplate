void run(int mode) {
    int n = mode == 1 ? 325007 : 125003;
    vector<int> a(n);
    for (int& x : a) x = mode == 1 ? (int)rng() : mode == 2 ? LLONG_MAX : rng() % 1009;
    a[0] = LLONG_MIN;
    a.back() = -1;
    watch.start();
    SparseSam sam;
    int u = 0;
    for (int x : a) u = sam.extend(u, x);
    watch.split();
    consume(sam.distinct());
    consume(sam.occurrences());
    u = 0;
    for (int x : a) {
        consume(sam.go(0, x));
        consume(u = sam.go(u, x));
        consume(sam.go(u, 0));
    }
}
