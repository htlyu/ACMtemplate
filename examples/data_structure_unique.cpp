// ABC346G。输入 n 和数组，输出至少有一个值恰好出现一次的非空子数组个数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

inline int unique_subarrays(const vector<int>& a) {
    int n = a.size(), ans = 0, len = 0;
    vector<int> prev(n), t(2 * n);
    map<int, int> last;
    for (int i = 1; i < n; ++i) {
        // 偶数槽是尚未合并的内部节点，先临时存直接命中的末次位置。
        int& v = t[2 * ((u64)a[i] % n)];
        prev[i] = exchange(v && a[v] != a[i] ? last[a[i]] : v, i);
    }
    for (int i = 1; i < n; ++i) {
        int p = prev[i], q = prev[p];
        // 仅维护已到达位置，合并当前刚完整的二进制块。
        for (int w = 1; !(i & w); w *= 2) {
            int k = 2 * (i - w);
            t[k] = min(w, t[k - w]) + min(w, t[k + w]);
        }
        auto add = [&](auto&& self, int l, int r) -> int {
            int k = l + r, w = r - l, old = min(w, t[k]);
            if (q <= l && r <= p)
                t[k] -= w;
            else if (p <= l)
                t[k] += w;
            else {
                int m = k / 2;
                if (q < m) t[k] += self(self, l, m);
                t[k] += self(self, m, r);
            }
            return min(w, t[k]) - old;
        };
        for (int r = i; r > q; r &= r - 1) len += add(add, r & (r - 1), r);
        ans += len;
    }
    return ans;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    cout << unique_subarrays(a) << '\n';
}
