// 读 n m q、m 条无向非负边和 q 次独立修改 (边号,新权)。输出 1 到 n 的距离。
// 新权 -1 表示临时删边，不可达输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

// 非负距离单调出队，等距后进先出。点号从 1 起，每轮每点至多确定一次。
struct RadixHeap {
    vector<unsigned> b[241];
    vector<int>& d;
    vector<char> in;
    u64 last = 0;

    explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {
        if (d.size() > UINT32_MAX) throw length_error("RadixHeap");
    }
    void push(int v, int x) {
        in[v] = 1;
        d[v] = x;
        // 最高不同的 4 位组，按组的位置和新数字排序。因 x≥last，新数字必非零。
        int h = bit_width(last ^ x);
        int j = (h - 1) / 4;
        b[h ? 15 * j + ((x >> (4 * j)) & 15) : 0].push_back(v);
    }
    int pop() {
        for (int i = 1;;) {
            while (!b[0].empty()) {
                int v = b[0].back();
                b[0].pop_back();
                if (exchange(in[v], 0)) return v;
            }
            while (i < 241 && b[i].empty()) ++i;
            if (i == 241) return last = 0;
            // 逆扫只留最后一次入桶，再按原顺序下放。每点每层至多下放一次。
            last = LLONG_MAX;
            for (auto& v : b[i] | views::reverse) {
                if (exchange(in[v], 0))
                    last = min<u64>(last, d[v]);
                else
                    v = 0;
            }
            for (int v : b[i])
                if (v) push(v, d[v]);
            b[i].clear();
            if (b[i].capacity() > d.size() / 241) b[i] = vector<unsigned>();
        }
    }
};

// 无向非负图。每次只修改一条边，查询后恢复。
struct ReplacementPaths {
    vector<int> without, through;

    ReplacementPaths(int n, const vector<array<int, 3>>& edges, int s, int t) {
        // 连续存放每个点的出边。仅点号和边号用 32 位。
        struct Arc {
            int w;
            unsigned v, id;
        };
        if (n >= UINT32_MAX || edges.size() > UINT32_MAX)
            throw length_error("ReplacementPaths");
        vector<int> start(n + 2);
        vector<Arc> g(edges.size() * 2);
        for (auto [u, v, w] : edges) ++start[u], ++start[v];
        partial_sum(start.begin(), start.end(), start.begin());
        for (int i = ssize(edges); i; --i) {
            auto [u, v, w] = edges[i - 1];
            g[--start[u]] = {w, (unsigned)v, (unsigned)i};
            g[--start[v]] = {w, (unsigned)u, (unsigned)i};
        }
        vector<int> a(n + 1), edge(n + 1), order;
        auto run = [&](int r) {
            vector<int> x(n + 1, graph_inf);
            RadixHeap q(x);
            q.push(r, 0);
            while (int u = q.pop()) {
                if (r == s) order.push_back(u);
                for (int i = start[u]; i < start[u + 1]; ++i) {
                    auto [w, v, id] = g[i];
                    if (w >= x[v] - x[u]) continue;
                    q.push(v, x[u] + w);
                    if (r == s) a[v] = u, edge[v] = id;
                }
            }
            return x;
        };
        auto f = run(s), d = s == t ? f : run(t);
        int m = edges.size(), k = 0;
        without.assign(m + 1, f[t]);
        through.assign(m + 1, graph_inf);
        // 父亲先出队。用负号标出路径，父数组改存段号，出队序前缀回填路径边。
        for (int v = t; a[v]; v = -a[v]) a[v] = -a[v];
        for (int v : order) {
            if (a[v] < 0)
                order[k++] = edge[v], a[v] = k;
            else
                a[v] = a[a[v]];
        }

        // 跨边按区间长度最高位分桶，非路径边的答案暂作链表。
        int h = bit_width((u64)k);
        vector<int> head(h), tag(k, graph_inf);
        for (int id = 1; id <= m; ++id) {
            auto [u, v, w] = edges[id - 1];
            through[id] = min<u64>({graph_inf, (u64)f[u] + d[v], (u64)f[v] + d[u]});
            int l = min(a[u], a[v]), r = max(a[u], a[v]);
            if (l < r && order[l] != id && through[id] < graph_inf - w)
                without[id] = exchange(head[bit_width((u64)(r - l)) - 1], id);
        }
        // 两个幂长段覆盖一次修改，逆扫只向右半段推标记，左半段仍用原位置。
        for (int j = h - 1; j >= 0; --j) {
            int b = 1LL << j;
            for (int id = head[j]; id; id = exchange(without[id], f[t])) {
                auto [u, v, w] = edges[id - 1];
                int x = through[id] + w;
                for (int i : {min(a[u], a[v]), max(a[u], a[v]) - b})
                    tag[i] = min(tag[i], x);
            }
            if (j)
                for (int i = k - b; i >= 0; --i)
                    tag[i + b / 2] = min(tag[i + b / 2], tag[i]);
        }
        for (int i = 0; i < k; ++i) without[order[i]] = tag[i];
    }
    int query(int id, int w = graph_inf) const {
        return min<u64>(without[id], (u64)through[id] + w);
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<array<int, 3>> edges(m);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;
    ReplacementPaths paths(n, edges, 1, n);
    while (q--) {
        int id, w;
        cin >> id >> w;
        int d = paths.query(id, w == -1 ? graph_inf : w);
        cout << (d == graph_inf ? -1 : d) << '\n';
    }
}
