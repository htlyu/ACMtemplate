// 输入 q 次 x y a b。每次先插入点 (x,y)，再输出所有已有点中最大的 aX+bY。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;

// 方向 (a,b) 在 b 非负时取上凸壳最大值，否则取下凸壳最大值。
inline vector<i128> prefix_dot_product(const vector<array<int, 4>>& ops) {
    using Dir = pair<int, int>;
    struct Point {
        int x;
        mutable int y;
        mutable const Point* next = nullptr;
        i128 value(Dir d) const { return (i128)x * d.first + (i128)y * d.second; }
        bool operator<(const Point& p) const { return x < p.x; }
        bool operator<(Dir d) const { return next && value(d) < next->value(d); }
    };
    vector<i128> ans(ops.size());
    int end[2]{}, mn = LLONG_MAX, mx = LLONG_MIN;
    for (int i = 0; i < ssize(ops); ++i) {
        auto [x, y, a, b] = ops[i];
        mn = min(mn, x);
        mx = max(mx, x);
        if (b)
            end[b < 0] = i + 1;
        else
            ans[i] = (i128)a * (a < 0 ? mn : mx);
    }
    for (int sign : {1, -1}) {
        set<Point, less<>> s;
        auto bad = [&](auto p, auto q, auto r) {
            i128 a = sign * ((i128)q->y - p->y), b = sign * ((i128)r->y - q->y);
            if ((a < 0) != (b < 0)) return a < 0;
            return (u128)a * ((u64)r->x - q->x) <= (u128)b * ((u64)q->x - p->x);
        };
        for (int i = 0; i < end[sign < 0]; ++i) {
            auto [x, y, a, b] = ops[i];
            auto q = s.insert(s.end(), Point{x, y});
            if (sign > 0 ? y >= q->y : y <= q->y) {
                q->y = y;
                auto r = next(q);
                if (q != s.begin() && r != s.end() && bad(prev(q), q, r)) {
                    s.erase(q);
                } else {
                    while (q != s.begin()) {
                        auto p = prev(q);
                        if (p == s.begin() || !bad(prev(p), p, q)) {
                            p->next = &*q;
                            break;
                        }
                        s.erase(p);
                    }
                    while (r != s.end() && next(r) != s.end() && bad(q, r, next(r)))
                        r = s.erase(r);
                    q->next = r == s.end() ? nullptr : &*r;
                }
            }
            if (b && (b < 0) == (sign < 0)) {
                Dir d{a, b};
                ans[i] = s.lower_bound(d)->value(d);
            }
        }
    }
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

    int q;
    cin >> q;
    vector<array<int, 4>> ops(q);
    for (auto& [x, y, a, b] : ops) cin >> x >> y >> a >> b;
    for (auto ans : prefix_dot_product(ops)) cout << to_decimal(ans) << '\n';
}
