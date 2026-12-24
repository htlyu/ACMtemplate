// 读 n、q、非负数组和 q 个闭区间。每个区间任选若干元素，输出最大异或和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

inline vector<u64> range_xor_max(const vector<u64>& a,
                                 const vector<pair<int, int>>& queries) {
    vector<int> head(a.size()), left(a.size() / 4 + 1, ssize(a));
    vector<u64> ans(queries.size());
    for (int i = 0; i < ssize(queries); ++i) {
        auto [l, r] = queries[i];
        ans[i] = exchange(head[r], i + 1);
        left[r / 4] = min(left[r / 4], l);
    }
    // 四个右端共用下界。只丢掉此后所有询问都不可能用的旧行。
    for (int r = ssize(left) - 1; r > 0; --r) left[r - 1] = min(left[r - 1], left[r]);
    array<pair<u64, int>, 64> row{};
    int first = 0;
    u64 all = 0;
    for (int r = 1; r < ssize(a); ++r) {
        // first 见证某段已取到全部置位，添加新位才使该见证失效。
        if ((a[r] | all) != all) first = 0;
        all |= a[r];
        pair z{a[r], r};
        while (z.first && z.second >= left[r / 4]) {
            auto& y = row[bit_width(z.first) - 1];
            if (y.second < z.second) swap(y, z);
            z.first ^= y.first;
        }
        for (int i = head[r]; i;) {
            int j = i - 1, l = queries[j].first;
            i = ans[j];
            u64 x = all;
            if (l > first) {
                x = 0;
                for (auto [y, t] : views::reverse(row))
                    if (t >= l) x = max(x, x ^ y);
                if (x == all) first = l;
            }
            ans[j] = x;
        }
    }
    return ans;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<u64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<pair<int, int>> queries(q);
    for (auto& [l, r] : queries) cin >> l >> r;
    for (u64 x : range_xor_max(a, queries)) cout << x << '\n';
}
