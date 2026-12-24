void run(int mode) {
    int n = 262143;
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; ++i) {
        int p = mode == 2    ? i / 2
                : mode       ? min(i - 1, n / 2)
                : i <= n / 2 ? i - 1
                             : i - n / 2;
        g[i].push_back(p);
        g[p].push_back(i);
    }
    watch.start();
    TreeHash t(g);
    watch.split();
    auto a = t.distinct_subtrees();
    watch.stop();
    consume(a);
    consume(t.parent);
    // 进程种子不同，按同一映射核对每个方向的递推关系。
    for (int u = 1; u <= n; ++u) {
        u64 h = 1;
        for (int v : g[u])
            if (v != t.parent[u]) h += TreeHash::mix(t.sub[v]);
        consume(h == t.sub[u]);
        int p = t.parent[u];
        if (p) h += TreeHash::mix(t.all[p] - TreeHash::mix(t.sub[u]));
        consume(h == t.all[u]);
    }
}
