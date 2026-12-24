void run(int mode) {
    int n = mode ? 500000 : 100000;
    int p = 1000000000000LL, q = p, r = p;
    vector<array<int, 3>> a(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, y, z] = a[i];
        x = rng() % p;
        y = rng() % q;
        z = rng() % r;
        if (mode == 2) {
            y = i * 1000000LL + 1;
            z = r - y;
            x = (i % 2 ? y : z);
        }
    }
    if (mode == 2) shuffle(a.begin(), a.end(), rng);
    watch.start();
    consume(winning_cards(p, q, r, a));
}
