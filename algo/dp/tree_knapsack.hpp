#ifndef ACM_DP_TREE_KNAPSACK
#define ACM_DP_TREE_KNAPSACK
// f 各段都含祖先的权值。进入时带父点、父表起点和剩余容量。
inline vector<int> tree_knapsack(const vector<vector<int>>& g, const vector<int>& w,
                                 int k, int root = 1) {
    if (g.size() <= 1 || !k) return {0};
    k = min<int>(k, ssize(g) - 1);

    vector<int> f{0};
    vector<array<int, 4>> st{{root, 0, 0, k}};
    while (!st.empty()) {
        auto [u, v, i, c] = st.back();
        st.pop_back();
        if (u) {
            int j = ssize(f);
            f.push_back(f[i] + w[u]);
            // 父表若只含单点，这棵子树的表就是后续答案，无需回溯合并。
            if (i && j != i + 1) st.push_back({0, j, i, c + 1});
            if (c <= 1) continue;
            for (int z : g[u])
                if (z != v) {
                    if (c == 2 || g[z].size() == 1)
                        f.push_back(f[j] + w[z]);
                    else
                        st.push_back({z, u, j, c - 1});
                }
            if (ssize(f) > j + 2) {
                int h = j + min(c, ssize(f) - j);
                partial_sort(f.begin() + j + 1, f.begin() + h, f.end(), greater<>());
                f.resize(h);
                for (int b = j + 2; b < h; b++) f[b] = i128(f[b]) + f[b - 1] - f[j];
            }
        } else {
            // u 为零时回溯，v 存子表起点。留出新增位置，子表接在最终父表之后。
            int x = v - i, y = ssize(f) - v, r = i + min(c, x + y);
            f.insert(f.begin() + v, r - v, LLONG_MIN);
            for (int s = x; s; --s)
                for (int t = min(c - s, y); t; --t) {
                    int& z = f[i + s + t - 1];
                    z = max(z, (int)(i128(f[i + s - 1]) + f[r + t - 1] - f[i]));
                }
            f.resize(r);
        }
    }
    return f;
}
#endif
