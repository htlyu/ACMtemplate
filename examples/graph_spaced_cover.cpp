// 读 n m 和 m 条无向边，最大化一个点覆盖内的最小编号差。只选一个点时差为 n。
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
    vector<array<int, 2>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v;
    // 间距须大于 k。块长 k，本块从 i 起的后缀有点选中则 p 必真。
    auto feasible = [&](int k) {
        TwoSat sat(n);
        for (auto [u, v] : edges) sat.add_or(u, v);
        int p = 0;
        for (int i = n; i; --i) {
            if (!p || i % k == 0)
                p = i;
            else {
                int q = sat.new_variable();
                sat.imply(i, -p);
                sat.imply(i, q);
                sat.imply(p, q);
                p = q;
            }
            if (i + k <= n) sat.imply(i + k, -p);
        }
        return sat.solve().has_value();
    };
    int l = 1, r = n;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (feasible(mid - 1))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l << '\n';
}
