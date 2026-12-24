// 动态区间第 k 小。读 n、m、初始数组和 m 条操作，C p v 赋值，Q l r k 查询。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

inline vector<int> parallel_kth(const vector<int>& a, const vector<array<int, 4>>& ops) {
    struct E {
        int32_t x, j;
        int y;
    };
    // 各位置的写入在槽区连续。c 暂存右端点，f 暂存当前活跃槽。
    vector<int> ans;
    vector<int32_t> c(a.size());
    for (auto [o, x, y, k] : ops)
        if (o == 'C') ++c[x];
    for (int i = 1; i < ssize(a); ++i) c[i] += c[i - 1] + 1;
    int n = c.empty() ? 0 : c.back();
    c.resize(n + 1);
    vector<int32_t> f(n + 1);
    vector<E> e;
    e.reserve(2 * n + ops.size() + 1 - a.size());
    e.resize(n);
    for (int i = 1; i < ssize(a); ++i) e[f[i] = c[i - 1]] = {1, -1, a[i]};
    for (auto [o, x, y, k] : ops) {
        if (o == 'Q')
            e.push_back({c[x - 1], int32_t(ans.size()), c[y]}), ans.push_back(k);
        else {
            e.push_back({f[x] + 1, -1, -1});
            e[++f[x]] = {0, -1, y};
            e.push_back({f[x] + 1, -1, 1});
        }
    }

    vector<E> b(e.size());
    auto go = [&](auto&& self, int l, int r, int n, auto& e, auto& b) -> void {
        while (l + n < r && e[r - 1].j < 0) --r;
        if (l + n == r) return;
        // 先消去不同值。高频候选放到边界，其余按均值下取整。
        int cand = 0, d = 0;
        i128 total = 0;
        for (int i = l; i < l + n; ++i) {
            int y = e[i].y;
            total += y;
            if (!d) cand = y;
            d += cand == y ? 1 : -1;
        }
        if (d == n) {
            for (int i = l + n; i < r; ++i)
                if (e[i].j >= 0) ans[e[i].j] = cand;
            return;
        }
        int m = 4 * d >= n ? cand - (i128(cand) * n > total)
                           : (total - (total < 0 ? n - 1 : 0)) / n,
            p = l, q = r;
        for (int i = l; i < l + n; ++i) {
            bool left = e[i].y <= m;
            b[left ? p++ : --q] = e[i];
            int k = c[i - l + 1] = p - l;
            if (left) f[k] = f[k - 1] + e[i].x;
        }
        // c 映射到左边，x-c[x] 映射到右边。首次左修改时才把前缀和转为树状数组。
        bool changed = false;
        for (int i = l + n; i < r; ++i) {
            auto [x, j, y] = e[i];
            bool left;
            if (j >= 0) {
                int z = 0;
                for (int k = c[y]; k; k = changed ? k & (k - 1) : 0) z += f[k];
                for (int k = c[x]; k; k = changed ? k & (k - 1) : 0) z -= f[k];
                if (!(left = ans[j] <= z)) ans[j] -= z;
                y = left ? c[y] : y - c[y];
            } else if ((left = c[x] > c[x - 1])) {
                if (!exchange(changed, true))
                    for (int k = c[n]; k; --k) f[k] -= f[k & (k - 1)];
                for (int k = c[x]; k <= c[n]; k += k & -k) f[k] += y;
            }
            b[left ? p++ : --q] = {left ? c[x] : x - c[x], j, y};
        }
        // 槽和事件一起反转，两边都是先槽、后按时间排列的事件。
        reverse(b.begin() + p, b.begin() + r);
        self(self, l, p, c[n], b, e);
        self(self, p, r, n - c[n], b, e);
    };
    go(go, 0, ssize(e), n, e, b);
    return ans;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<array<int, 4>> ops;
    while (m--) {
        char op;
        int x, y, k = 0;
        cin >> op >> x >> y;
        if (op == 'Q') cin >> k;
        ops.push_back({op, x, y, k});
    }
    for (int value : parallel_kth(a, ops)) cout << value << '\n';
}
