#ifndef ACM_MATH_EXGCD
#define ACM_MATH_EXGCD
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
#endif

#ifndef ACM_MATH_POSITIVE_SOLUTIONS
#define ACM_MATH_POSITIVE_SOLUTIONS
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
#endif
