void run(int mode) {
    int n = mode == 0   ? 60000
            : mode == 1 ? 160000
                        : 12000,
        q = mode == 0   ? 60000
            : mode == 1 ? 120000
                        : 60;
    vector<int> a(n), cost(q);
    for (int& x : a) x = rng() % (1LL << 30);
    for (int i = 0; i < q; ++i)
        cost[i] = mode == 2 ? 1LL << (29 - i % 30) : int64_t(rng() % 1000000000);
    auto make = [&](auto& t) {
        if constexpr (requires { t.build(span<const int>(a)); })
            t.build(a);
        else
            for (int x : a) t.insert(x);
    };
    watch.start();
    OrderedTreap t(1234);
    make(t);
    watch.split();
    for (int x : cost) t.subtract_ge(x);
    auto ans = t.subtraction_counts();
    watch.stop();
    consume(ans);
}
