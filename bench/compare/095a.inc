void run(int mode) {
    int n = mode == 0 ? 40000 : mode == 1 ? 250000 : 70000, m = 0;
    vector<array<int, 2>> edges;
    int k = mode == 0 ? 113 : mode == 1 ? 42 : 4;
    // 长度各异的独立交错路，每层只新放开一条，剩余左点均孤立。
    for (int len = 1; len <= k; ++len) {
        int l = m;
        for (int i = 1; i < len; ++i) edges.push_back({l + i, l + i});
        for (int i = 1; i < len; ++i) edges.push_back({l + i, l + i + 1});
        edges.push_back({l + len, l + 1});
        m += len;
    }
    if (mode == 2)
        for (int i = 1; i <= 45000; ++i)
            edges.push_back({1 + i % 10, 1 + (int)(rng() % 10)});
    watch.start();
    BipartiteMatching f(n, m, edges);
    watch.stop();
    // 翻转边归属正确，且全体未匹配左点都找不到增广路。
    vector<vector<int>> g(n + 1);
    vector<char> seen(n + 1);
    vector<int> q;
    for (auto [u, v] : edges) g[u].push_back(v);
    int cnt = 0;
    for (int u = 1; u <= n; ++u)
        if (int v = f.left[u]) {
            assert(f.right[v] == u && ranges::find(g[u], v) != g[u].end());
            ++cnt;
        } else
            q.push_back(u), seen[u] = 1;
    for (int v = 1; v <= m; ++v)
        if (f.right[v]) assert(f.left[f.right[v]] == v);
    for (int i = 0; i < ssize(q); ++i)
        for (int v : g[q[i]]) {
            int w = f.right[v];
            assert(w);
            if (!seen[w]) q.push_back(w), seen[w] = 1;
        }
    assert(cnt == f.size);
    consume(cnt);
}
