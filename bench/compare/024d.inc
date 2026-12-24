void run(int mode) {
    int n = mode == 0 ? 100000 : 200000;
    vector<int> parent(n + 1), color(n + 1);
    for (int i = 1; i <= n; ++i) {
        if (i > 1) parent[i] = mode == 2 ? i - 1 : 1 + rng() % (i - 1);
        color[i] = mode == 2 ? 1 : 1 + rng() % (mode ? n : 1000);
    }
    auto solve = [&]<class F>() {
        if constexpr (requires { F::modes(parent, color); })
            return F::modes(parent, color);
        else {
            F f(n);
            vector<int> root(n + 1), ans(n + 1);
            for (int i = n; i >= 1; --i) {
                root[i] = f.add(root[i], color[i]);
                ans[i] = f.mode(root[i]).second;
                int p = parent[i];
                if (p) root[p] = f.merge(root[p], root[i]);
            }
            return ans;
        }
    };
    watch.start();
    auto result = solve.template operator()<FrequencyForest<>>();
    consume(result);
    watch.stop();
}
