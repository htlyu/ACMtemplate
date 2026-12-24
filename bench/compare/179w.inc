void run(int mode) {
    int n = mode ? 1048579 : 65473;
    DynamicBitset b(n);
    for (int i = 0; i < n; i++)
        if (rng() % (mode == 2 ? 1024 : 3) == 0) b.set(i);
    vector<int> indices(500000);
    for (int& x : indices) x = int64_t(rng() % (n + 120)) - 63;
    watch.start();
    for (int x : indices) consume(b.window(x));
    for (int x : indices) consume(b.find_next(x));
    for (int r = 0; r < (mode == 0 ? 100 : mode == 1 ? 12 : 160); r++) {
        b.flip(r);
        for (int j = b.find_first(); j < n; j = b.find_next(j)) consume(j);
    }
    consume(b.w);
}
