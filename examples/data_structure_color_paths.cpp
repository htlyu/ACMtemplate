// 输入 n、颜色数组（值域 1..n）及树的 n-1 条边。
// 逐行输出每种颜色至少出现一次的无向简单路径数，包含单点路径。
#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<int> color_path_counts(const vector<int>& color,
                              const vector<pair<int, int>>& edges) {
    int n = max<int>(0, ssize(color) - 1);
    vector<int> left(n + 1), next(2 * n), ans(n + 1);
    int m = 2;
    for (auto [x, y] : edges)
        for (int u : {x, y}) {
            auto& h = left[u];
            next[m] = h ? exchange(next[h], m) : (h = m);
            ++m;
        }
    int i = left[n], t = n;
    ranges::fill(left, n);
    // 树的环形邻接表给出唯一轮廓，i 的下一条弧为反向弧在表中的后继。
    // 回程弧的后继已用过，改存非正快照。left[c] 计仍未结算的点。
    for (int s = 2; s < 2 * n; ++s) {
        auto [x, y] = edges[i / 2 - 1];
        if (i & 1) swap(x, y);
        int c = color[x], j = next[i ^ 1];
        if (next[i] > 0) {
            next[i ^ 1] = t - left[c];
        } else {
            --t;
            ans[c] += left[c]--;
            c = color[y];
            int k = left[c] - t + next[i];
            left[c] -= k;
            ans[c] += k * left[c];
        }
        i = j;
    }
    if (n) ans[color[n]] += left[color[n]];
    return ans;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> color(n + 1);
    for (int i = 1; i <= n; ++i) cin >> color[i];
    vector<pair<int, int>> edges(n - 1);
    for (auto& [x, y] : edges) cin >> x >> y;
    auto ans = color_path_counts(color, edges);
    for (int i = 1; i <= n; ++i) cout << ans[i] << '\n';
}
