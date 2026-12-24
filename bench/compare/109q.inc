void run(int mode) {
    int k = mode == 0 ? 500 : mode == 1 ? 480 : 120;
    int d = mode == 0 ? 130 : mode == 1 ? 258 : 1026, n = k * d + 2;
    Dinic f(n);
    vector<int> order;
    for (int i = 0; i < k; ++i) {
        int a = 2 + i * d, b = a + d - 1;
        f.add_edge(1, a, 1);
        f.add_edge(b, n, 1);
        for (int j = a; j < b; ++j) f.add_edge(j, j + 1, 1);
        if (mode == 2) {
            for (int j = 1; j <= 25; ++j) f.add_edge(a, a + 1, 1);
            for (int j = 1; j <= 25; ++j) f.add_edge(a + 1, a + 1, 1);
        }
        order.push_back(f.add_edge(a, b, 1));
    }
    shuffle(order.begin(), order.end(), rng);
    int sent = f.max_flow(1, n);
    assert(sent == k);
    vector<int> loss(k);
    watch.start();
    for (int i = 0; i < k; ++i) loss[i] = remove_flow_edge(f, 1, n, order[i]);
    watch.stop();
    for (auto x : loss) assert(!x);
    vector<int> bal(n + 1);
    for (int i = 1; i <= f.edge_count(); ++i) {
        auto [u, v, c, x] = f.edge(i);
        assert(x >= 0 && x <= c);
        bal[u] += x;
        bal[v] -= x;
    }
    for (int i : order) assert(f.edge(i).capacity == 0);
    bal[1] -= k;
    bal[n] += k;
    for (int v : bal) assert(!v);
    assert(!f.min_cut(1)[n]);
    consume(loss);
    consume(sent);
}
