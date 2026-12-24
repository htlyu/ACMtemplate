// 读 n、k 和 k 个按时间排列的可翻面闭区间，两面各煎 n 单位时间。
// 输出 Full 与最少翻面数。无法均分时间时输出 Hungry。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// f[j] 为当前朝上面受热 j 的最小翻面数，g[x] 为 f[x-d..x] 的最小值。
inline optional<int> min_flips(int n, const vector<pair<int, int>>& windows) {
    if (!n) return 0;
    int j = 0, z = 0, u = 0;

    for (auto [l, r] : windows) {
        if (l - u > n) return nullopt;
        if (l <= n && n <= r) return 1;
        if (l > n) {
            while (windows[j].second < l - n) ++j;
            if (windows[j].first <= r - n) return 2;
        }
        z = l == r ? gcd(z, l) : 1;
        u = r;
    }
    if (u < n || n % z) return nullopt;
    int k = windows.size();
    // 三次视作首位为零的四次。固定首尾，查中间两刻的差。
    for (int j = -1; j < (k <= n / k ? k : 0); ++j) {
        auto [a, b] = j < 0 ? pair{0LL, 0LL} : windows[j];
        for (auto [c, d] : windows)
            if (c - b > n) {
                int p = 0;
                for (auto [l, r] : windows) {
                    if (r - a >= n) break;
                    while (windows[p].first <= d - n || windows[p].second - l < c - b - n)
                        ++p;
                    if (windows[p].first - r <= d - a - n) return 3 + (j >= 0);
                }
            }
    }
    // 最少 h 次翻面满足 (h+1)^2 <= 4n+1，另留两格避免无穷加二回绕。
    constexpr uint32_t inf = UINT32_MAX - 2;
    vector<uint32_t> f(n + 1, inf), g(n + 1);
    f[0] = 0;
    for (auto [l, r] : windows) {
        int d = r - l, s = max(0LL, l - n), t = min(n, r);
        if (d <= 2) {
            // 时刻 z 翻面只交换 x 与 z-x 的角色。后一式重复翻面不会改善。
            for (int z = l; z <= r; ++z)
                for (int x = max(0LL, z - n); 2 * x < z; ++x) {
                    f[x] = min(f[x], f[z - x] + 1);
                    f[z - x] = min(f[z - x], f[x] + 1);
                }
        } else {
            // 窗长 d+1，拼相邻块后缀与前缀。右端对齐，最左块可短。
            for (int b = t; b >= s; b -= d + 1) {
                int a = max(s, b - d);
                uint32_t p = inf, q = inf;
                for (int i = a; i <= b; i++) g[i] = p = min(p, f[i]);
                if (b < t)
                    for (int i = b; i > b - d; i--)
                        g[i + d] = min(g[i + d], q = min(q, f[max(s, i)]));
            }
            for (int i = max(0LL, r - n); i <= t; i++)
                f[i] = min({f[i], g[i] + 2, g[r - i] + 1});
        }
        if (f[n] == 4) return 4;
    }
    if (f[n] == inf) return nullopt;
    return f[n];
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> intervals(k);
    for (auto& [l, r] : intervals) cin >> l >> r;
    if (auto ans = min_flips(n, intervals))
        cout << "Full\n" << *ans << '\n';
    else
        cout << "Hungry\n";
}
