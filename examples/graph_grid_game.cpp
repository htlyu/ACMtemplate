// 读 n m 和由 .、# 组成的棋盘。先手放子，之后轮流走向相邻且没到过的空格。
// 无法行动者输。输出 WIN 和所有必胜放子坐标，否则输出 LOSE。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct BipartiteMatching {
    int size = 0;
    vector<int> left, right;
    BipartiteMatching(int n, int m, const vector<array<int, 2>>& edges)
        : left(n + 1), right(m + 1) {
        vector<int> b(n + 2), rows;
        for (auto [u, v] : edges) {
            if (!b[u]++) rows.push_back(u);
            if (!left[u] && !right[v]) left[u] = v, right[v] = u, ++size;
        }
        int bound = min<int>(m, rows.size());
        if (size == bound) return;
        partial_sum(b.begin(), b.end(), b.begin());
        vector<int> a(edges.size()), q, d(n + 1);
        for (auto [u, v] : edges) a[--b[u]] = v;
        while (size < bound) {
            q.clear();
            d[0] = 0;
            for (int u : rows)
                if ((d[u] = left[u] ? 0 : -1)) q.push_back(u);
            for (int j = 0; j < ssize(q) && !d[0]; ++j) {
                int u = q[j];
                for (int i = b[u]; i < b[u + 1]; ++i)
                    if (int w = right[a[i]]; !d[w]) d[w] = d[u] - 1, q.push_back(w);
            }
            if (!d[0]) break;
            // 负层号首次入栈时改作非负游标。0 号左点代表任意空闲右点。
            for (int s : rows)
                if (!left[s]) {
                    q.assign(1, s);
                    while (!q.empty()) {
                        int u = q.back(), &i = d[u];
                        if (i < 0) i = b[u];
                        if (i == b[u + 1])
                            q.pop_back();
                        else if (int v = a[i++]; d[right[v]] == -ssize(q) - 1) {
                            if (right[v])
                                q.push_back(right[v]);
                            else {
                                ++size;
                                for (int x : q | views::reverse)
                                    right[v] = x, swap(left[x], v);
                                q.clear();
                            }
                        }
                    }
                }
        }
    }
};

struct BipartiteCover {
    int size;
    vector<char> left, right, required_left, required_right;
    BipartiteCover(int n, int m, const vector<array<int, 2>>& e)
        : right(m + 1), required_left(n + 1), required_right(m + 1) {
        BipartiteMatching f(n, m, e);
        size = f.size;
        vector<int> next;
        auto mark = [&](int side, auto& mate, auto& rev, auto& req) {
            vector<int> q;
            for (int i = 1; i < ssize(mate); ++i)
                if (mate[i])
                    req[i] = 1;
                else
                    q.push_back(i);
            if (q.empty()) return;
            vector<int> h(mate.size(), -1);
            next.resize(e.size());
            for (int i = 0; i < ssize(e); ++i) next[i] = exchange(h[e[i][side]], i);
            for (int j = 0; j < ssize(q); ++j)
                for (int i = h[q[j]]; i >= 0; i = next[i]) {
                    int v = rev[e[i][!side]];
                    if (req[v]) req[v] = 0, q.push_back(v);
                }
        };
        mark(0, f.left, f.right, required_left);
        mark(1, f.right, f.left, required_right);
        left = required_left;
        for (int v = 1; v <= m; ++v) right[v] = f.right[v] && !left[f.right[v]];
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> grid(n + 1);
    vector<vector<int>> id(n + 2, vector<int>(m + 2));
    int left = 0, right = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> grid[i];
        for (int j = 1; j <= m; ++j)
            if (grid[i][j - 1] == '.') id[i][j] = ((i + j) & 1) ? ++left : ++right;
    }
    vector<array<int, 2>> edges;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (id[i][j] && ((i + j) & 1))
                for (int v : {id[i - 1][j], id[i + 1][j], id[i][j - 1], id[i][j + 1]})
                    if (v) edges.push_back({id[i][j], v});
    BipartiteCover cover(left, right, edges);
    bool win = false;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) {
            int v = id[i][j];
            if (!v) continue;
            // 从某个最大匹配可不覆盖的点出发，先手可沿匹配边应对。
            if (((i + j) & 1) ? cover.required_left[v] : cover.required_right[v])
                continue;
            if (!win) cout << "WIN\n";
            win = true;
            cout << i << ' ' << j << '\n';
        }
    if (!win) cout << "LOSE\n";
}
