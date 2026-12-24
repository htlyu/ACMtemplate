void run(int mode) {
    int n = mode ? 131072 : 16383, q = mode ? 6500 : 20000;
    DynamicBitset a(n), b(n);
    for (int i = 0; i < n; i++) {
        a.set(i, rng() % 3 == 0);
        b.set(i, rng() % 7 == 0);
    }
    vector<int> pos(q);
    for (int& i : pos) i = rng() % n;
    watch.start();
    for (int i : pos) {
        if (mode == 2)
            consume((a & b).count());
        else
            consume(a.count());
        a.flip(i);
    }
    consume(a.w);
}
