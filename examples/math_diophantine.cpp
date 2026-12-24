// 读 T 组 a,b,c，求 ax+by=c，a、b 为正。无整数解输出 -1。
// 有正整数解时输出数量与 x、y 的最小值和最大值，否则输出 x、y 各自的最小正值。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

struct Bezout {
    i128 gcd, x, y;
};
inline Bezout exgcd(int a, int b) {
    int x = 1, y = 0, u = 0, v = 1;
    while (b) {
        if (b == 1 || b == -1) return {1, b * u, b * v};
        int q = a / b;
        a = exchange(b, a % b);
        x = exchange(u, x - q * u);
        y = exchange(v, y - q * v);
    }
    if (a < 0) return {-i128(a), -x, -y};
    return {a, x, y};
}

struct PositiveSolutions {
    i128 count, min_x, min_y, max_x, max_y;
};
// 仅没有正整数解时仍返回 x、y 各自最小的正值。
inline optional<PositiveSolutions> positive_solutions(int a, int b, int c) {
    assert(a > 0 && b > 0);
    auto [d, x, y] = exgcd(a, b);
    int g = d;
    if (c % g) return nullopt;
    a /= g, b /= g, c /= g;
    x = x * c % b;
    if (x <= 0) x += b;
    y = (c - a * x) / b;
    if (y <= 0) return PositiveSolutions{0, x, y % a + a, 0, 0};
    int k = ((int)y - 1) / a;
    return PositiveSolutions{k + 1, x, y - a * k, x + b * k, y};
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
void solve() {
    int a, b, c;
    cin >> a >> b >> c;
    auto result = positive_solutions(a, b, c);
    if (!result) {
        cout << "-1\n";
        return;
    }
    auto [count, x, y, xmax, ymax] = *result;
    if (count) cout << to_decimal(count) << ' ';
    cout << to_decimal(x) << ' ' << to_decimal(y);
    if (count) cout << ' ' << to_decimal(xmax) << ' ' << to_decimal(ymax);
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
