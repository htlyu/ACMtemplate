// 读 n m 及 m 条无自环边 (u,v,颜色,非负权值)。选边构成匹配，未选的同色边也各成匹配。
// 输出 Yes、最小的最大选边权值、数量和边号，空集权值为 0。无解输出 No。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

// 正负 i 分别表示变量 i 为真、为假，辅助变量和原变量共用编号。
struct TwoSat {
    int n;
    vector<int32_t> head{0};
    vector<array<int32_t, 2>> edges{{}};

    TwoSat(int n) : n(n) { new_variable(n); }
    // 连续添加 k 个变量，返回第一个的编号。
    int new_variable(int k = 1) {
        int p = ssize(head) / 2;
        if (k < 0 || k > INT32_MAX / 2 - p) throw length_error("TwoSat");
        head.resize(2 * (p + k) + 1);
        return p + 1;
    }
    static int id(int x) { return 2 * abs(x) - (x < 0); }
    void arc(int x, int y) {
        if (ssize(edges) > INT32_MAX) throw length_error("TwoSat");
        int u = id(x);
        edges.push_back({(int32_t)id(y), head[u]});
        head[u] = ssize(edges) - 1;
    }
    void imply(int x, int y) {
        arc(x, y);
        arc(-y, -x);
    }
    void add_or(int x, int y) { imply(-x, y); }
    void force(int x) { arc(-x, x); }

    // 格子唯一由行列确定。两个轴各限制至多选一。
    template <class A = vector<int>> void at_most_one(const A& a) {
        int m = a.size();
        if (m <= 7) {
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < i; ++j) imply(a[i], -a[j]);
            return;
        }
        int w = ceil(sqrt(m)), h = (m + w - 1) / w;
        int col = new_variable(w + h), row = col + w;
        for (int i = 0; i < m; ++i) {
            imply(a[i], col + i % w);
            imply(a[i], row + i / w);
        }
        at_most_one(views::iota(col, row));
        at_most_one(views::iota(row, row + h));
    }

    optional<vector<int>> solve() const {
        auto [cnt, c] = scc_ids<int32_t>(ssize(head) - 1, [&, p = head](int u) mutable {
            auto [v, i] = edges[p[u]];
            p[u] = i;
            return v;
        });
        vector<int> a(n + 1);
        for (int i = 1; 2 * i < ssize(head); ++i) {
            if (c[2 * i] == c[2 * i - 1]) return nullopt;
            if (i <= n) a[i] = c[2 * i] < c[2 * i - 1];
        }
        return a;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> color(m + 1), w(m + 1), order(m);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v >> color[i] >> w[i];
        g[u].push_back(i);
        g[v].push_back(i);
    }
    TwoSat sat(m);
    for (auto& a : g) {
        ranges::sort(a, {}, [&](int i) { return color[i]; });
        int pairs = 0;
        for (int i = 1; i < ssize(a); ++i)
            if (color[a[i - 1]] == color[a[i]]) {
                // 两对同色冲突或三条同色边，都至少要选两条。
                if (++pairs > 1) {
                    cout << "No\n";
                    return 0;
                }
                sat.add_or(a[i - 1], a[i]);
            }
        sat.at_most_one(a);
    }
    // high[u] 为能从“边 i 不选”推出 u 的最大 w[i]。降序传播，每点只入队一次。
    iota(order.begin(), order.end(), 1LL);
    ranges::sort(order, greater{}, [&](int i) { return w[i]; });
    vector<int> high(sat.head.size()), q;
    for (int i : order) {
        auto push = [&](int u) {
            if (!high[u] && w[i]) {
                high[u] = w[i];
                q.push_back(u);
            }
        };
        push(sat.id(-i));
        while (!q.empty()) {
            int u = q.back();
            q.pop_back();
            for (int j = sat.head[u]; j; j = sat.edges[j][1]) push(sat.edges[j][0]);
        }
    }
    // 若不选 i 能推出选 j，至少得容许两者中较轻者。
    int best = 0;
    for (int i = 1; i <= m; ++i) best = max(best, min(w[i], high[sat.id(i)]));
    for (int i = 1; i <= m; ++i)
        if (w[i] > best) sat.force(-i);
    auto answer = sat.solve();
    if (!answer) {
        cout << "No\n";
        return 0;
    }
    cout << "Yes\n" << best << ' ' << ranges::count(*answer, 1LL) << '\n';
    for (int i = 1; i <= m; ++i)
        if ((*answer)[i]) cout << i << ' ';
    cout << '\n';
}
