void run(int mode) {
    int n = mode == 0 ? 15000 : 42000;
    vector<array<int, 5>> p(n);
    for (auto& a : p) {
        for (auto& x : a) x = mode == 2 ? rng() % 9 : (int)rng();
        a[4] = (int)(rng() % 1000) - (mode == 1 ? 0 : 350);
    }
    watch.start();
    consume((i128)dominance_chain(p).value());
}
