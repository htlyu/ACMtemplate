#ifndef ACM_MISC_RANDOM_DATA
#define ACM_MISC_RANDOM_DATA
struct RandomData {
    mt19937_64 rng;
    explicit RandomData(u64 seed) : rng(seed) {}
    int integer(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
    vector<int> sequence(int n, int l, int r) {
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = integer(l, r);
        return a;
    }
    vector<pair<int, int>> tree(int n) {
        vector<pair<int, int>> e(n);
        for (int i = 0; i < n; ++i) e[i].first = i + 1;
        ranges::shuffle(e, rng);
        for (int i = 1; i < n; ++i) e[i].second = e[integer(0, i - 1)].first;
        if (n) e.erase(e.begin());
        return e;
    }
    vector<pair<int, int>> graph(int n, int m, bool connected = false) {
        if (n < 0 || m < 0 || (connected && (!n || m < n - 1)))
            throw invalid_argument("invalid graph size");
        i128 total = (i128)n * (n - 1) / 2;
        if (m > total) throw invalid_argument("too many edges");
        vector<pair<int, int>> e;
        if (connected) e = tree(n);
        e.reserve(m);
        for (auto& [u, v] : e)
            if (u > v) swap(u, v);
        // 稠密时枚举补图，稀疏时每批抽当前缺口，再归并去重。
        if ((i128)m * 4 > total) {
            vector<char> used(total);
            for (auto [u, v] : e) used[(i128)(u - 1) * (2 * n - u) / 2 + v - u - 1] = 1;
            vector<int> free;
            free.reserve(total - e.size());
            for (int i = 0; i < ssize(used); ++i)
                if (!used[i]) free.push_back(i);
            ranges::shuffle(free, rng);
            for (int i = e.size(); i < m; ++i) used[free.back()] = 1, free.pop_back();
            e.clear();
            int k = 0;
            for (int i = 1; i <= n; ++i)
                for (int j = i + 1; j <= n; ++j)
                    if (used[k++]) e.emplace_back(i, j);
        } else {
            ranges::sort(e);
            while (ssize(e) < m) {
                int k = e.size();
                for (int i = k; i < m; ++i) {
                    int u = integer(1, n), v = integer(1, n);
                    if (u != v) e.push_back(minmax(u, v));
                }
                sort(e.begin() + k, e.end());
                inplace_merge(e.begin(), e.begin() + k, e.end());
                e.erase(unique(e.begin(), e.end()), e.end());
            }
        }
        ranges::shuffle(e, rng);
        return e;
    }
    vector<array<int, 3>> weighted(const vector<pair<int, int>>& edges, int l, int r) {
        vector<array<int, 3>> a;
        a.reserve(edges.size());
        for (auto [u, v] : edges) a.push_back({u, v, integer(l, r)});
        return a;
    }
};
#endif
