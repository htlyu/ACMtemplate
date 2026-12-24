// 数颜色。读 n、m、初始颜色和 m 条操作，R p c 染色，Q l r 求不同颜色数。
#include <bits/stdc++.h>
using namespace std;

#define int long long

inline vector<int> mo_updates(vector<int> a, const vector<array<int, 3>>& ops, auto add,
                              auto del, auto get) {
    int m = ranges::count(ops, 'Q', [](auto& o) { return o[0]; });
    if (!m) return {};
    int n = ssize(a) - 1, u = ssize(ops) - m;
    int b = max(n / sqrtl(m), cbrtl((long double)n * n * u / m)) + 1, k = n / b + 1;
    vector<vector<array<int, 4>>> row(k * k);
    vector<pair<int, int>> change;
    int id = 0;
    for (auto [op, x, y] : ops)
        if (op == 'Q') {
            int i = x / b, j = y / b;
            row[i * k + (i & 1 ? k - 1 - j : j)].push_back(
                {x, y, (int)change.size(), id++});
        } else
            change.emplace_back(x, y);
    vector<int> ans(m);
    int l = 1, r = 0, t = 0;
    auto apply = [&](int i) {
        auto& [p, v] = change[i];
        if (l <= p && p <= r) del(a[p]), add(v);
        swap(a[p], v);
    };
    bool rev = false;
    for (auto& q : row)
        if (!q.empty()) {
            if (rev) ranges::reverse(q);
            rev = !rev;
            for (auto [x, y, z, i] : q) {
                if (x > r || y < l) {
                    while (l <= r) del(a[l++]);
                    l = x;
                    r = x - 1;
                }
                // 先缩到交集，改时间后再扩展。
                while (l < x) del(a[l++]);
                while (r > y) del(a[r--]);
                while (t < z) apply(t++);
                while (t > z) apply(--t);
                while (l > x) add(a[--l]);
                while (r < y) add(a[++r]);
                ans[i] = get();
            }
        }
    return ans;
}

inline vector<int> distinct_with_updates(vector<int> a, vector<array<int, 3>> ops) {
    vector<int*> p;
    for (int& x : a) p.push_back(&x);
    for (auto& [op, x, y] : ops)
        if (op == 'R') p.push_back(&y);
    ranges::sort(p, {}, [](int* x) { return *x; });
    int d = 0, last = 0, ans = 0;
    for (int* x : p) {
        if (*x != last) ++d, last = *x;
        *x = d;
    }
    vector<int> count(d + 1);
    auto add = [&](int x) { ans += !count[x]++; };
    auto del = [&](int x) { ans -= !--count[x]; };
    return mo_updates(move(a), ops, add, del, [&] { return ans; });
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<array<int, 3>> ops;
    while (m--) {
        char op;
        int l, r;
        cin >> op >> l >> r;
        ops.push_back({op, l, r});
    }
    for (int value : distinct_with_updates(a, ops)) cout << value << '\n';
}
