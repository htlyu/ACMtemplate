void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 400000 : 300000;
    vector<vector<int>> groups;
    if (mode == 0) {
        vector<int> a(n);
        iota(a.begin(), a.end(), 1LL);
        shuffle(a.begin(), a.end(), rng);
        for (int& x : a)
            if (rng() & 1) x = -x;
        for (int i = 0; i < n;) {
            int len = min(n - i, 1LL << (rng() % 8));
            groups.emplace_back(a.begin() + i, a.begin() + i + len);
            i += len;
        }
    } else if (mode == 1) {
        auto& a = groups.emplace_back(n);
        iota(a.begin(), a.end(), 1LL);
    }
    watch.start();
    TwoSat s(n);
    if (mode == 2) {
        s.force(1);
        for (int i = 1; i < n; ++i) s.add_or(-i, i + 1);
    } else {
        for (auto& a : groups) {
            s.at_most_one(a);
            s.force(a.back());
        }
    }
    watch.split();
    auto x = s.solve();
    if (mode == 2) {
        s.force(-n);
        consume(s.solve());
    }
    watch.stop();
    assert(x);
    consume(x);
}
