void run(int mode) {
    int k = mode == 0 ? 210 : mode == 1 ? 980 : 1760;
    int n = 2 * k + 2, s = 1, t = n, q = mode == 2 ? 1 : k;
    vector<array<int, 4>> e;
    if (!mode) {
        for (int i = 2; i < k + 2; ++i) {
            e.push_back({s, i, 1, 0});
            e.push_back({i + k, t, 1, 0});
            for (int j = 0; j < 17; ++j) {
                int v = j ? k + 2 + rng() % k : i + k;
                int w = rng() % 500000;
                e.push_back({i, v, 1, w - 300000});
            }
        }
    } else if (mode == 1) {
        for (int i = 2; i < k + 2; ++i) {
            int w = rng() % 3000;
            e.push_back({s, i, 1, -w});
            e.push_back({i, i + k, 1, w});
            e.push_back({i, k + 2 + int64_t(rng() % k), 1, w});
            e.push_back({i + k, t, 1, 7});
        }
    } else {
        // 两条镜像星链分别挑战头插和尾插。非负初值便于比较势算法。
        for (int i = 0; i < k; ++i) {
            e.push_back({s, 2 + i, 1, i});
            e.push_back({s, n - 1 - i, 1, k - 1 - i});
            e.push_back({i + 2, i + 1 == k ? t : i + 3, 1, 0});
            e.push_back({i + k + 2, i + k + 3, 1, 0});
        }
    }
    watch.start();
    MinCostFlow<long double> f(n, 1e-12L);
    for (auto [u, v, c, w] : e) f.add_edge(u, v, c, w / 10000.0L);
    // 未送流的正价自环。早期缩放版会回退，定稿可忽略这个单价。
    f.add_edge(s, s, 1, 0x1p-512L);
    watch.split();
    auto a = f.send(s, t, q);
    watch.stop();
    assert(!f.flow(ssize(e) + 1));
    assert(a && a->first == q);
    vector<int> b(n + 1);
    i128 total = 0;
    for (int i = 0; i < ssize(e); ++i) {
        auto [u, v, c, w] = e[i];
        int x = f.flow(i + 1);
        assert(0 <= x && x <= c);
        b[u] += x;
        b[v] -= x;
        total += i128(x) * w;
    }
    b[s] -= q;
    b[t] += q;
    for (int x : b) assert(!x);
    assert(abs(a->second * 10000 - total) < 1e-5L);
    consume(pair{q, total});
}
