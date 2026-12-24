// 多组输入，每组读 n,k 和 n-1 条带权树边，遇 0 0 结束。
// 每组输出路径权值和不超过 k 的无序异点对数量。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

inline int centroid_pairs(const WeightedGraph& g, int limit) {
    int n = ssize(g) - 1, ans = 0;
    if (n < 2) return 0;
    if (n > UINT32_MAX) throw length_error("centroid_pairs");
    // 高位为距离。低 32 位先记点号，逆序累加子树大小时改为分支号。
    constexpr i128 B = 1LL << 32;
    vector<uint32_t> p(n + 1), sz(n + 1);
    vector<int> todo{1};
    vector<i128> a, b;
    while (!todo.empty()) {
        int c = todo.back();
        todo.pop_back();
        p[c] = c; // 已分治的点以自己为父。
        i128 lo = 0, hi = 0;
        int pairs = 0;
        a.assign(1, c);
        for (auto [v, w, id] : g[c])
            if (p[v] != v) {
                int l = a.size();
                p[v] = c;
                a.push_back(w * B + v);
                for (int i = l; i < ssize(a); ++i) {
                    int u = (uint32_t)a[i];
                    i128 d = a[i] - u;
                    lo = min(lo, d);
                    hi = max(hi, d);
                    sz[u] = 1;
                    for (auto [x, y, k] : g[u])
                        if (p[x] != x && x != p[u]) {
                            p[x] = u;
                            a.push_back(d + y * B + x);
                        }
                }
                int m = ssize(a) - l, next = 0;
                for (int i = ssize(a) - 1; i > l; --i) {
                    int u = (uint32_t)a[i];
                    a[i] += v - u;
                    if (!next && 2LL * sz[u] >= m) next = u;
                    sz[p[u]] += sz[u];
                }
                pairs += l * m;
                if (m > 1) todo.push_back(next ? next : v);
            }
        sz[c] = 1;
        if ((lo >> 32) * 2 > limit) continue;
        if ((hi >> 32) * 2 <= limit) {
            ans += pairs;
            continue;
        }
        if (a.size() < 512)
            ranges::sort(a);
        else {
            b.resize(a.size());
            for (int k = 32; k < 128 && ((hi - lo) >> k); k += 10) {
                int count[1024]{};
                auto digit = [&](i128 x) { return ((x - lo) >> k) & 1023; };
                for (i128 x : a) ++count[digit(x)];
                partial_sum(count, count + 1024, count);
                for (i128 x : views::reverse(a)) b[--count[digit(x)]] = x;
                a.swap(b);
            }
        }
        // sz 现在是各分支在窗口内的剩余人数。
        for (int l = 0, r = ssize(a) - 1; l < r;) {
            if ((a[l] >> 32) + (a[r] >> 32) > limit)
                --sz[(uint32_t)a[r--]];
            else {
                ans += r - l + 1 - sz[(uint32_t)a[l]]--;
                ++l;
            }
        }
    }
    return ans;
}

// 无向边两条弧共用输入编号。
inline WeightedGraph weighted_graph(int n, const vector<array<int, 3>>& edges,
                                    bool undirected = false) {
    WeightedGraph g(n + 1);
    vector<int> deg(n + 1);
    for (auto [u, v, w] : edges) {
        ++deg[u];
        if (undirected) ++deg[v];
    }
    for (int u = 1; u <= n; ++u) g[u].reserve(deg[u]);
    int id = 0;
    for (auto [u, v, w] : edges) {
        g[u].emplace_back(v, w, ++id);
        if (undirected) g[v].emplace_back(u, w, id);
    }
    return g;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    while (cin >> n >> k && n) {
        vector<array<int, 3>> edges(n - 1);
        for (auto& [u, v, w] : edges) cin >> u >> v >> w;
        cout << centroid_pairs(weighted_graph(n, edges, true), k) << '\n';
    }
}
