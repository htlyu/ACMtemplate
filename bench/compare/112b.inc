void run(int mode) {
    int n = mode == 2 ? 180000 : 1700000, m = mode == 0 ? 0 : mode == 2 ? 60 : 850001;
    string s(n, 'a'), t(m, 'b');
    if (mode == 2) {
        for (auto& c : t) c = 'a' + rng() % 4;
        watch.start();
        for (int i = 0; i < n; ++i) consume(kmp(string_view(s).substr(i, i % 55), t));
        return;
    }
    if (m) t.back() = 'a';
    watch.start();
    auto v = kmp(s, t);
    watch.stop();
    consume(v);
}