void run(int mode) {
    int n = mode ? 1048583 : 317, q = 3200000;
    DynamicBitset b(n);
    for (int i = 0; i < n; ++i)
        if (rng() & 1) b.set(i);
    vector<int32_t> p(q);
    for (auto& x : p) x = rng() % n;
    watch.start();
    for (int x : p) {
        if (!mode) b.flip(x);
        if (mode == 1) b.set(x);
        if (mode == 2) b.set(x, b[(x + 103) % n]);
        if (mode == 2 && (x & 255) == 0) b.flip((x + 41) % n);
    }
    watch.stop();
    consume(b.w);
    consume(b.count());
}