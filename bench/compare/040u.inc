void run(int mode) {
    int n = 100000, q = 200000;
    vector<int> a(n), keys(q);
    auto key = [&](int i) -> int {
        return mode == 0 ? int64_t(rng()) : mode == 1 ? i : int64_t(rng() % 7) - 3;
    };
    for (int i = 0; i < n; ++i) a[i] = key(i);
    for (int i = 0; i < q; ++i) keys[i] = key(n + i);
    watch.start();
    OrderedTreap t(1234);
    for (int x : a) t.insert(x);
    watch.split();
    for (int i = 0; i < q; ++i) {
        int& x = a[i % n];
        consume(t.erase(x));
        consume(t.insert(x = keys[i]));
        if (i % 4096 == 0) consume(t.kth(n / 2));
    }
    watch.stop();
    consume(t.size());
}
