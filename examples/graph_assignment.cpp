// 最大权完美匹配。读两侧点数 n、边数 m 和 m 条边 (左点,右点,权)。
// 重边取最重。无解输出 Impossible，否则输出总权及右侧每个点匹配的左点。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

struct Assignment {
    i128 weight;
    vector<int> right;
};
inline optional<Assignment> maximum_assignment(const vector<vector<optional<int>>>& w) {
    int n = max<int>(0, ssize(w) - 1);
    constexpr i128 inf = i128(1) << 120;
    vector<int> m(n + 1), p(n + 1), id(n + 1);
    vector<i128> b(n + 1, LLONG_MIN), d(n + 1);

    iota(id.begin(), id.end(), 0LL);
    // 列最大值是初始可行势。列势只增，未插入行的所有约化费用均非负。
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (w[i][j]) b[j] = max(b[j], i128(*w[i][j]));
    i128 ans = accumulate(b.begin() + 1, b.end(), i128(0));
    for (int i = 1; i <= n; ++i) {
        m[0] = i;
        int y = 0, k = n, h = n + 1 - i;
        i128 z;
        // id 前 h 个是空列，末尾是已定列。相同距离优先通往空列。
        while (true) {
            int x = m[y], at = 0;
            // 非虚列的匹配边紧，用列势和匹配权反推行势。
            i128 a = y ? d[y] + *w[x][y] - b[y] : 0;
            z = inf;
            for (int t = 1; t <= k; ++t) {
                int j = id[t];
                i128 r = w[x][j] ? a + b[j] - *w[x][j] : inf;
                if (!y || r < d[j]) d[j] = r, p[j] = y;
                if (d[j] < z) {
                    z = d[j];
                    at = t;
                    // 只有空列能直接结束增广，否则同距列仍须全部松弛。
                    if (t <= h && z == d[y]) break;
                }
            }
            if (!at) return nullopt;
            y = id[at];
            swap(id[at], id[at <= h ? h : k--]);
            if (!m[y]) break;
        }
        ans -= z;
        for (int t = k + 1; t <= n; ++t) {
            int j = id[t];
            b[j] += z - d[j];
        }
        while (y) m[y] = m[p[y]], y = p[y];
    }
    m[0] = 0;
    return Assignment{ans, move(m)};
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
    int n, m;
    cin >> n >> m;
    vector<vector<optional<int>>> w(n + 1, vector<optional<int>>(n + 1));
    while (m--) {
        int x, y, weight;
        cin >> x >> y >> weight;
        if (!w[x][y] || weight > *w[x][y]) w[x][y] = weight;
    }
    auto ans = maximum_assignment(w);
    if (!ans) return cout << "Impossible\n", 0;
    cout << to_decimal(ans->weight) << '\n';
    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << ans->right[i];
    }
    cout << '\n';
}
