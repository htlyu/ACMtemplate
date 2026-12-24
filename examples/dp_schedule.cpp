// 读 n、启动时间 s 与 n 对 (耗时, 非负费用系数)。按顺序分批完成任务。
// 每批的完成时刻乘以本批费用系数之和，求最小总费用。
// 时间、启动时间允许有符号。各前缀 DP 值需在 i128 内。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;
using u128 = __uint128_t;

struct LowerHull {
    struct Point {
        i128 x, y;
        i128 eval(i128 k) const { return u128(y) - u128(k) * x; }
    };
    // 点依次对应 h[first..]。h 只存每点首次取优的整数斜率。
    deque<Point> p;
    vector<i128> h;
    int first = 0;
    void add(i128 x, i128 y) {
        constexpr u128 B = u128(1) << 127;
        i128 t = 0;
        while (!p.empty()) {
            auto [u, v] = p.back();
            assert(x >= u);
            if (x == u && y >= v) return;
            if (x > u) {
                u128 d = u128(x) - u;
                bool up = y > v;
                u128 a = up ? u128(y) - v - 1 : u128(v) - y;
                if (d > 1) a /= d;
                if (up && a >= B - 1) return;
                t = up ? a + 1 : -min(a, B);
                if (t > h.back()) break;
            }
            p.pop_back();
            h.pop_back();
        }
        h.push_back(p.empty() ? i128(B) : t);
        p.push_back({x, y});
    }
    i128 query(i128 k) const {
        auto a = h.begin() + first;
        return p[upper_bound(a, h.end(), k) - a - 1].eval(k);
    }
    // 调用后，连普通查询的斜率也不能低于本次 k。
    i128 query_increasing(i128 k) {
        while (first + 1 < ssize(h) && h[first + 1] <= k) ++first, p.pop_front();
        if (first * 2 >= ssize(h)) h.erase(h.begin(), h.begin() + first), first = 0;
        return p.front().eval(k);
    }
};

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
    int n, s;
    cin >> n >> s;
    vector<pair<int, int>> a(n);
    i128 total = 0;
    for (auto& [t, c] : a) {
        cin >> t >> c;
        total += c;
    }
    LowerHull hull;
    i128 time = 0, cost = 0, f = 0;
    for (auto [t, c] : a) {
        hull.add(cost, f);
        time += t;
        cost += c;
        f = hull.query(time + s) + u128(time) * cost + u128(s) * total;
    }
    cout << to_decimal(f) << '\n';
}
