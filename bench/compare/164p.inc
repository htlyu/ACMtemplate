void run(int mode) {
    int t = 8;
    vector<vector<int>> a(t);
    vector<int> rank(t), ans(t);
    auto build = [&](auto&& self, int n, int k, int step) -> vector<int> {
        vector<int> v(n, LLONG_MAX);
        if (step == (mode == 1 ? 4 : 3)) {
            int j = 0;
            for (int x = LLONG_MIN + 4; x != LLONG_MAX; x = midpoint(x, LLONG_MAX) + 1)
                v[j++] = x;
            return v;
        }
        vector<int> id(n);
        iota(id.begin(), id.end(), 0LL);
        auto mark = [&](int i) {
            id[i] = -1;
            v[i] = LLONG_MIN + step;
        };
        int d = sqrt(n);
        if (mode == 0) {
            mark(0);
            for (int i = d / 2; i < n; i += d) mark(i);
        } else if (mode == 1) {
            for (int i = 0; i < n / d; ++i) mark(i * d + i % d);
            for (int i = 0; i < n / d; ++i) swap(id[i], id[i * d + i % d]);
        } else {
            mark(0);
            mark(k - 1);
        }
        rotate(id.begin(), id.end() - 1, id.end());
        auto p = partition(id.begin(), id.end(), [](int x) { return x < 0; });
        auto tail = self(self, id.end() - p, k - (p - id.begin()), step + 1);
        for (int j = 0; j < ssize(tail); ++j) v[p[j]] = tail[j];
        return v;
    };
    for (int j = 0; j < t; ++j) {
        int n = 65537 + 2 * j;
        rank[j] = n / 2;
        a[j] = build(build, n, rank[j], 0);
        a[j].insert(a[j].begin(), 0);
    }
    watch.start();
    for (int j = 0; j < t; ++j)
        ans[j] = kth_smallest(a[j], 1, ssize(a[j]) - 1, rank[j]).value();
    watch.stop();
    for (int j = 0; j < t; ++j) {
        assert(ans[j] == LLONG_MAX);
        for (int i = rank[j]; i < ssize(a[j]); ++i) assert(a[j][i] == LLONG_MAX);
    }
    consume(ans);
}
