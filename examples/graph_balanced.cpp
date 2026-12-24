// 读偶数 n 与两张 n 阶权值表。每张表恰好选用 n/2 行，输出最大完美匹配权。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

inline i128 balanced_assignment(const vector<vector<int>>& a,
                                const vector<vector<int>>& b) {
    int n = max<int>(0, ssize(a) - 1);
    assert(n % 2 == 0);
    const i128 inf = i128(1) << 120;
    vector<int> type(n + 1, -1), prev(n + 1), id(n + 1);
    vector<i128> d(n + 1);
    iota(id.begin(), id.end(), 0LL);
    for (int i = 1; i <= n; ++i)
        d[i] = (i128)*ranges::max_element(a[i] | views::drop(1)) -
               *ranges::max_element(b[i] | views::drop(1));
    ranges::sort(d | views::drop(1));
    i128 t = n ? (d[n / 2] + d[n / 2 + 1]) / 2 : 0, best = -inf, cap = inf;
    auto w = [&](int x, int j) {
        i128 u = a[x][j], v = b[x][j] + t;
        return type[x] < 0 ? max(u, v) : type[x] ? v : u;
    };
    // m 是列匹配，p 是列势。col 非零时只释放改色行，再增广一次。
    auto dfs = [&](auto&& self, int col, int k, auto m, auto p) -> void {
        for (int i = col ? exchange(m[col], 0LL) : 1; i <= n; ++i) {
            m[0] = i;
            int u = 0, h = n;
            i128 z;
            do {
                int x = m[u], at = 0;
                i128 base = u ? d[u] + w(x, u) - p[u] : 0;
                z = inf;
                for (int j = 1; j <= h; ++j) {
                    int v = id[j];
                    i128 r = base + p[v] - w(x, v);
                    if (!u || r < d[v]) d[v] = r, prev[v] = u;
                    if (d[v] < z || (d[v] == z && !m[v])) z = d[v], at = j;
                }
                u = id[at];
                swap(id[at], id[h--]);
            } while (m[u]);
            for (int j = h + 2; j <= n; ++j) p[id[j]] += z - d[id[j]];
            while (u) m[u] = m[prev[u]], u = prev[u];
            if (col) break;
        }
        i128 hi = 0;
        vector<pair<i128, int>> gap;
        gap.reserve(n);
        for (int j = 1; j <= n; ++j) {
            int x = m[j];
            hi += w(x, j);
            if (type[x] < 0) gap.emplace_back(b[x][j] + t - a[x][j], j);
        }
        if (hi <= best) return;
        // 在当前排列中选增益最大的 k 行用 B，得到一个可行解。
        ranges::sort(gap, greater<>());
        int h = gap.size(), need = k;
        i128 lo = hi;
        for (int i = 0; i < h; ++i) {
            i128 z = gap[i].first;
            need -= z > 0;
            if ((i < k) != (z > 0)) lo -= abs(z);
        }
        best = max(best, lo);
        if (hi <= best || best >= cap) return;
        if (!col) {
            vector z(n + 1, vector<pair<i128, int>>(n + 1));
            auto color = [&](int x, int j) { return b[x][j] + t > a[x][j]; };
            // 给选 B 的损失加同一价格，允许各列独立选行。
            cap = hi + k * gap[k].first;
            ranges::fill(d, inf);
            for (int u = 1; u <= n; ++u) {
                int x = m[u];
                for (int v = 1; v <= n; ++v) {
                    i128 l = w(x, u) - a[x][v], r = w(x, u) - b[x][v] - t;
                    d[v] = min(d[v], min(l, r + gap[k].first) + p[v] - p[u]);
                    z[u][v] = {min(l, r), (l > r) - color(x, u)};
                }
            }
            for (int i = 1; i <= n; ++i) cap -= d[i];
            if (cap <= best) return;
            // 由 i 到 h 再到 j，接原弧 j 到 i 闭环，按 B 的数量变化记最低损失。
            vector<i128> loss(2 * n, inf);
            for (int h = 1; h <= n; ++h)
                for (int i = 1; i <= n; ++i)
                    for (int j = 1; j <= n; ++j) {
                        auto [a1, c] = z[i][h];
                        auto [b1, e] = z[h][j];
                        i128 sum = a1 + b1;
                        if (sum < z[i][j].first) z[i][j] = {sum, c + e};
                        if (i > h || j > h) continue;
                        int x = m[j], y = c + e - color(x, j);
                        i128 u = sum + w(x, j);
                        loss[abs(y)] = min(loss[abs(y)], u - a[x][i]);
                        loss[abs(y + 1)] = min(loss[abs(y + 1)], u - b[x][i] - t);
                    }
            // 若模数不整除配额差，至少有一个环的变化也不能被它整除。
            for (int m = 2; m <= 2 * n; ++m)
                if (need % m) {
                    i128 step = inf;
                    for (int j = 1; j < 2 * n; ++j)
                        if (j % m) step = min(step, loss[j]);
                    cap = min(cap, hi - step);
                }
        }
        // 前 k+1 项里必有一行改 A，或从第 k 项往后必有一行改 B。
        int c = k < h && gap[k].first > 0;
        for (int i = k - !c; i >= 0 && i < h && best < min(cap, hi); i += c ? -1 : 1) {
            int j = gap[i].second;
            type[m[j]] = !c;
            self(self, j, c ? i : k - 1, m, p);
            type[m[j]] = c;
        }
        for (auto [v, j] : gap) type[m[j]] = -1;
    };
    dfs(dfs, 0, n / 2, vector<int>(n + 1), vector<i128>(n + 1));
    return best - t * (n / 2);
}

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    auto read = [&] {
        vector<vector<int>> w(n + 1, vector<int>(n + 1));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) cin >> w[i][j];
        return w;
    };
    auto a = read(), b = read();
    cout << to_decimal(balanced_assignment(a, b)) << '\n';
}
