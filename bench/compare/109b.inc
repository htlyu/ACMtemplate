void run(int mode) {
    int k = mode == 1 ? 45000 : mode == 0 ? 16000 : 700;
    int n = mode == 2 ? 4 * k + 2 : k + 4;
    Dinic f(n);
    vector<int> order;
    if (mode == 0) {
        // 平行小边替换大流。每次成功都经过同一个结点。
        f.add_edge(1, 2, k);
        f.add_edge(3, n, k);
        for (int i = 1; i <= k; ++i) f.add_edge(2, 4, 1);
        f.add_edge(4, 3, k);
        order.push_back(f.add_edge(2, 3, k));
    } else if (mode == 1) {
        f.add_edge(1, 2, k);
        f.add_edge(3, n, k);
        for (int i = 1; i <= k; ++i) f.add_edge(2, 3 + i, 1), f.add_edge(3 + i, 3, 1);
        order.push_back(f.add_edge(2, 3, k));
    } else {
        for (int i = 1; i <= k; ++i) {
            int a = i + 1, b = a + k;
            f.add_edge(1, a, 3);
            f.add_edge(b, n, 3);
            f.add_edge(a, b + k, 1);
            f.add_edge(b + k, b, 1);
            f.add_edge(a, b + 2 * k, 1);
            f.add_edge(b + 2 * k, b, 1);
            order.push_back(f.add_edge(a, b, 3));
        }
    }
    if (mode == 2) shuffle(order.begin(), order.end(), rng);
    int sent = f.max_flow(1, n);
    vector<int> loss(order.size());
    watch.start();
    for (int i = 0; i < ssize(order); ++i) loss[i] = remove_flow_edge(f, 1, n, order[i]);
    watch.stop();
    vector<i128> bal(n + 1);
    for (int i = 1; i <= f.edge_count(); ++i) {
        auto [u, v, c, x] = f.edge(i);
        assert(x >= 0 && x <= c);
        bal[u] += x;
        bal[v] -= x;
    }
    for (int i : order) assert(f.edge(i).capacity == 0);
    int final = sent - accumulate(loss.begin(), loss.end(), 0LL);
    bal[1] -= final;
    bal[n] += final;
    for (i128 x : bal) assert(!x);
    assert(!f.min_cut(1)[n]);
    consume(loss);
    consume(final);
}
