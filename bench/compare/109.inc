void run(int mode) {
    int k = mode == 0 ? 700 : mode == 1 ? 1500 : 750, n = mode == 2 ? 30000 : 3 * k + 2;
    Dinic f(n);
    vector<int> order;
    // 随机二分图可有多个完美匹配，固定对角路径满流，使初始残量逐弧一致。
    auto occupied = [&](int u, int v, int c) {
        int id = f.add_edge(u, v, c);
        if (!mode) swap(f.arc[2 * id].cap, f.arc[2 * id + 1].cap);
        return id;
    };
    if (!mode) {
        for (int i = 1; i <= k; ++i) {
            order.push_back(occupied(1, 1 + i, 1));
            occupied(1 + k + i, n, 1);
            occupied(1 + i, 1 + k + i, 1);
            for (int j = 0; j < 8; ++j) f.add_edge(1 + i, 2 + k + rng() % k, 1);
        }
    } else {
        for (int i = 1; i <= k; ++i) {
            int u = 1 + i, v = 1 + i + k, w = v + k, c = 2 + rng() % 50;
            if (mode == 2 && i % 3 == 0) {
                order.push_back(f.add_edge(1, n, c));
                continue;
            }
            f.add_edge(1, u, c);
            f.add_edge(v, n, c);
            order.push_back(f.add_edge(u, v, c));
            if (mode == 1) {
                f.add_edge(u, w, c / 2);
                f.add_edge(w, v, c);
            }
        }
    }
    shuffle(order.begin(), order.end(), rng);
    int sent = mode ? f.max_flow(1, n) : k;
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
