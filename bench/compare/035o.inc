void run(int mode) {
    int n = 300000;
    int p = mode == 0 ? 13 : 1000000000000LL, q = 1000000000000LL, r = q;
    vector<array<int, 3>> a(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, y, z] = a[i];
        if (!mode) x = rng() % p, y = rng() % q, z = rng() % r;
        if (mode == 1) x = i * 3000000LL, y = x + 1, z = i * 1000000LL;
        if (mode == 2) x = i + 1, y = n - i, z = (i & 1) ? 0 : r;
    }
    if (mode == 2) shuffle(a.begin(), a.end(), rng);
    watch.start();
    consume(winning_cards(p, q, r, a));
}