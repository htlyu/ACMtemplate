// 读 n 组 (a,b)，依次输出选 1..n 项时 sum(a) - max(b) 的最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;

inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}

// 按 b 取前 len 项，链按 a 降序。s 为前 k 大之和，p 指向第 k 大。
inline vector<i128> top_k_penalty(vector<pair<int, int>> a) {
    int n = a.size();
    auto sort_key = [&] {
        vector<pair<int, int>> buf;
        radix_sort(a, buf);
    };
    if (!ranges::is_sorted(a, greater<>(), &pair<int, int>::first)) {
        sort_key();
        ranges::reverse(a);
    }
    vector<i128> ans;
    if (ranges::is_sorted(a, {}, &pair<int, int>::second)) {
        ans.resize(n + 1);
        i128 s = 0;
        for (int i = 1; i <= n; i++) ans[i] = (s += a[i - 1].first) - a[i - 1].second;
        return ans;
    }
    int z = n / 64 + 2;
    vector<int> t(n + 1), prev(z), next(z);
    vector<u64> bit(z, ~0ULL);
    for (int i = 1; i < z; i++) prev[i] = i - 1, next[i - 1] = i;
    // 非空字串成双向链。秩 0 和末尾多出的位是哨兵，左右都严格越过 p。
    auto right = [&](int p) {
        int i = p / 64;
        u64 w = bit[i] & (~1ULL << (p % 64));
        if (!w) w = bit[i = next[i]];
        return i * 64 + countr_zero(w);
    };
    auto left = [&](int p) {
        int i = p / 64;
        u64 w = bit[i] & ((1ULL << (p % 64)) - 1);
        if (!w) w = bit[i = prev[i]];
        return i * 64 + 63 - countl_zero(w);
    };
    for (int i = 1; i <= n; ++i) {
        t[i] = a[i - 1].first;
        a[i - 1] = {a[i - 1].second, i};
    }
    sort_key();
    ans.resize(n + 1);
    int len = n;
    auto solve = [&](auto&& self, int l, int r, int lo, int hi, int k, int p,
                     i128 s) -> void {
        if (l > r) return;
        // 删除的逆序恰是恢复顺序，断开的字还记得左右邻居。
        while (len < hi) {
            int j = a[len++].second;
            int i = j / 64;
            if (!bit[i]) next[prev[i]] = prev[next[i]] = i;
            bit[i] |= 1ULL << (j % 64);
        }
        bool flat = a[lo - 1].first == a[hi - 1].first;
        int m = flat ? l : (l + r) / 2, b = hi, q = max(lo, m);
        while (k > m) --k, s -= t[p], p = left(p);
        while (k < m) ++k, p = right(p), s += t[p];
        ans[m] = s - a[hi - 1].first;
        if (flat) {
            while (k < r) p = right(p), s += t[p], ans[++k] = s - a[hi - 1].first;
            return;
        }
        int chosen = p, full = p;
        i128 sum = s;
        // 缩短时前 m 大和不增，罚值不小于第 q 项，同分保留较长前缀。
        while (len > q && s - a[q - 1].first > ans[m]) {
            int j = a[--len].second;
            int i = j / 64;
            if (!(bit[i] ^= 1ULL << (j % 64)))
                next[prev[i]] = next[i], prev[next[i]] = prev[i];
            if (j <= p) p = right(p), s += i128(t[p]) - t[j];
            i128 z = s - a[len - 1].first;
            if (z > ans[m]) ans[m] = z, b = len, chosen = p;
        }
        self(self, l, m - 1, lo, b, m, chosen, ans[m] + a[b - 1].first);
        self(self, m + 1, r, b, hi, m, full, sum);
    };
    solve(solve, 1, n, 1, n, 0, 0, 0);
    return ans;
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
    vector<pair<int, int>> items(n);
    for (auto& [a, b] : items) cin >> a >> b;
    auto ans = top_k_penalty(move(items));
    for (int i = 1; i <= n; ++i) cout << to_decimal(ans[i]) << '\n';
}
