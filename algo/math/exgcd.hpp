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
