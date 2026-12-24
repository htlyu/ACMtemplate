void run(int mode) {
    int n = mode ? 250007 : 180001;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i) {
        int x = mode == 0 ? countr_zero((u64)i + 1) : mode == 1 ? i % 37 : i == n - 1;
        a[i] = {x, (int)rng()};
    }
    watch.start();
    BorderSeries b;
    for (auto [x, v] : a) consume(b.append(x, v));
}
