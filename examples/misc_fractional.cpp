// 读 n、L 以及各站的位置与正收益 (x,b)。从 0 站开始，只能走向编号更大的站。
// 每趟路费为 sqrt(abs(x[i]-x[j]-L))，输出总路费与收益之比最小的到达路线。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

// 从 0 走到 n，站点收益为正。按回算比值更新，向下调整试价以防抵消。
inline pair<long double, vector<int>> min_ratio_route(const vector<int>& x,
                                                      const vector<int>& b, int len) {
    int n = ssize(x) - 1;
    assert(n > 0 && x.size() == b.size());
    vector<long double> f(n + 1), low(n + 1);
    auto cost = [&](int j, int i) { return sqrtl(abs((i128)x[i] - x[j] - len)); };
    auto high = x;
    for (int j = 1; j < n; j++) high[j] = max(high[j - 1], high[j]);
    long double best = cost(0, n) / b[n];
    vector<int> path{n}, v, pre(n + 1);
    for (int step = 0; step < 256 && best > 0; step++) {
        auto price = best * (1 - 8.L * (n + 1) * LDBL_EPSILON);
        for (int i = 1; i <= n; ++i) {
            f[i] = INFINITY;
            for (int j = i - 1; j >= 0 && low[j] < f[i]; --j) {
                if (f[j] >= f[i]) continue;
                long double c = cost(j, i);
                if (x[j] == high[j] && (i128)x[j] + len <= x[i] && low[j] + c >= f[i])
                    break;
                auto s = f[j] + c;
                if (s < f[i]) f[i] = s, pre[i] = j;
            }
            f[i] -= price * b[i];
            low[i] = min(low[i - 1], f[i]);
        }
        long double sum = 0;
        i128 gain = 0;
        v.clear();
        for (int i = n; i; i = pre[i])
            sum += cost(pre[i], i), gain += b[i], v.push_back(i);
        if (sum / gain >= best) break;
        best = sum / gain;
        path.swap(v);
    }
    ranges::reverse(path);
    return {best, move(path)};
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, len;
    cin >> n >> len;
    vector<int> x(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) cin >> x[i] >> b[i];
    auto [score, path] = min_ratio_route(x, b, len);
    for (int i = 0; i < ssize(path); ++i) {
        if (i) cout << ' ';
        cout << path[i];
    }
    cout << '\n';
}
