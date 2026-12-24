// 读 n、m，构造和为 m 的 n 个正整数。无解输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    if (n <= 0 || m < n) return cout << "-1\n", 0;
    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << (m / n + (i <= m % n));
    }
    cout << '\n';
}
