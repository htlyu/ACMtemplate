void run(int mode) {
    int n = 10000, m = 10000;
    vector<array<int, 2>> edges;
    if (mode == 2) {
        int k = 640;
        n = m = 2 * k;
        for (int i = 1; i <= k; ++i) edges.push_back({i, i});
        for (int i = 1; i <= k; ++i) edges.push_back({i, i + k});
        for (int i = k + 1; i <= 2 * k; ++i)
            for (int j = 1; j <= k; ++j) edges.push_back({i, j});
    } else {
        if (mode == 1) n = 16000, m = 18000;
        for (int i = 1; i <= n; ++i)
            for (int j = 0; j < (mode ? 24 : 8); ++j) {
                int v = 1 + rng() % m;
                edges.push_back({i, v});
            }
        shuffle(edges.begin(), edges.end(), rng);
    }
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
