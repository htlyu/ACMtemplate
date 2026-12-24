// 读 n、q、非负数组及 q 个闭区间，输出每个区间中 数值 × 出现次数 的最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;

inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo) {
    vector<decltype(init)> ans(q.size());
    if (q.empty()) return ans;
    auto [b, head, next] = mo_order(n, ssize(q), [&](int i) { return q[i]; }, true);
    int mid = -1;
    for (int p : head) {
        mid += b;
        int r = mid;
        auto best = init;
        for (int i = p; i >= 0; i = next[i]) {
            auto [x, y] = q[i];
            while (r < y) best = add(++r, best);
            auto cur = best;
            for (int j = min(y, mid); j >= x; --j) cur = add(j, cur);
            ans[i] = cur;
            for (int j = x; j <= min(y, mid); ++j) undo(j);
        }
        while (r > mid) undo(r--);
    }
    return ans;
}

struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

inline vector<i128> max_frequency_product(const vector<int>& a,
                                          const vector<pair<int, int>>& q) {
    auto id = Ranks(a).id;
    vector<int> count(a.size());
    auto add = [&](int i, i128 best) { return max(best, (i128)a[i] * ++count[id[i]]); };
    auto undo = [&](int i) { --count[id[i]]; };
    return rollback_mo(ssize(a) - 1, q, i128{}, add, undo);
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
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<pair<int, int>> queries(q);
    for (auto& [l, r] : queries) cin >> l >> r;
    for (i128 x : max_frequency_product(a, queries)) cout << to_decimal(x) << '\n';
}
