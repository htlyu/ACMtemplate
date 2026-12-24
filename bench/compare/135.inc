void run(int mode) {
    int n = mode == 2 ? 120007 : mode ? 750001 : 200003;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i)
        a[i] = {mode == 2 ? i % 65 : mode ? 0 : (int)(rng() % 7), (int)rng()};
    watch.start();
    BorderSeries b;
    for (auto [x, v] : a) consume(b.append(x, v));
}
