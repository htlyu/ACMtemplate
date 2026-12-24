void run(int mode) {
    int k = mode ? 880 : 700, n = (mode ? 4 : 2) * k + 2;
    Dinic f(n);
    vector<int> order;
    // 随机二分图可有多个完美匹配，固定对角路径满流，使初始残量逐弧一致。
    auto occupied = [&](int u, int v, int c) {
        int id = f.add_edge(u, v, c);
        if (!mode) swap(f.arc[2 * id].cap, f.arc[2 * id + 1].cap);
        return id;
    };
    for (int i = 0; i < k; ++i) {
        int u = i + 2, v = u + k, a = v + k, b = a + k;
        int w = mode ? 1 + rng() % 200 : 1;
        occupied(1, u, w);
        int last = occupied(v, n, w);
        int mid = occupied(u, v, w);
        order.push_back(mode ? mid : last);
        if (!mode) {
            for (int j = 0; j < 8; ++j) f.add_edge(u, k + 2 + rng() % k, w);
        } else {
            f.add_edge(mode == 1 ? 1 : u, a, w);
            f.add_edge(a, b, w);
            f.add_edge(b, mode == 1 ? v : n, w);
        }
    }
    ranges::shuffle(order, rng);
    int sent = mode ? f.max_flow(1, n) : k;
    for (int id : order) assert(f.edge(id).capacity == f.edge(id).flow);
    vector<int> lost(k);
    watch.start();
    for (int i = 0; i < k; ++i) lost[i] = remove_flow_edge(f, 1, n, order[i]);
    watch.stop();
    for (auto x : lost) assert(x == !mode);
    int final = sent - accumulate(lost.begin(), lost.end(), 0LL);
    vector<i128> bal(n + 1);
    for (int id = 1; id <= f.edge_count(); ++id) {
        auto [u, v, c, x] = f.edge(id);
        assert(x >= 0 && x <= c);
        bal[u] += x;
        bal[v] -= x;
    }
    for (int id : order) assert(!f.edge(id).capacity);
    bal[1] -= final;
    bal[n] += final;
    for (auto x : bal) assert(!x);
    assert(!f.min_cut(1)[n]);
    consume(lost);
    consume(final);
}
