// 读 n m 和 m 个限制 (l,r,k)，要求区间 [l,r] 至少有 k 个 1。
// 输出满足所有限制且 1 最少的长度 n 二进制序列，无解输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// [l,r] 至少有 k 个 1，缺几个就选区间内最右的几个 0。
inline optional<vector<int>> minimum_ones(int n, const vector<array<int, 3>>& limits) {
    vector<int> a(n + 1), next(limits.size() + 1);
    for (int i = 1; i <= ssize(limits); ++i) {
        auto [l, r, k] = limits[i - 1];
        if (k > r - l + 1) return nullopt;
        if (k > 0) next[i] = exchange(a[r], i);
    }
    int t = 0;
    for (int r = 1; r <= n; ++r) {
        int i = a[r];
        a[++t] = r; // a[1..t] 存零位置，t <= r，不会覆盖后续桶头。
        for (; i; i = next[i]) {
            auto [l, b, k] = limits[i - 1];
            int cap = r - l + 1 - k;
            while (t > cap && a[t - cap] >= l) --t;
        }
    }
    for (int r = n; r; --r) {
        a[r] = a[t] != r;
        t -= !a[r];
    }
    return a;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> limits(m);
    for (auto& [l, r, k] : limits) cin >> l >> r >> k;
    auto a = minimum_ones(n, limits);
    if (!a) {
        cout << "-1\n";
        return 0;
    }
    for (int i = 1; i <= n; ++i) cout << (*a)[i] << ' ';
    cout << '\n';
}
