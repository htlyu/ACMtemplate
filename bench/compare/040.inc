void run(int mode) {
    int n = mode == 1   ? 160000
            : mode == 2 ? 12000
                        : 60000,
        q = mode == 1   ? 120000
            : mode == 2 ? 60
                        : 60000;
    vector<int> a(n), c(q);
    for (auto& x : a) x = rng() % (1LL << 30);
    for (int i = 0; i < q; ++i)
        c[i] = mode == 2 ? 1LL << (29 - i % 30) : (int)(rng() % 1000000000);
    watch.start();
    OrderedTreap t(1234);
    for (int x : a) t.insert(x);
    watch.split();
    for (int x : c) t.subtract_ge(x);
    auto ans = t.subtraction_counts();
    watch.stop();
    consume(ans);
}
