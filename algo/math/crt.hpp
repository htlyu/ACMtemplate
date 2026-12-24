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

#ifndef ACM_MATH_CRT
#define ACM_MATH_CRT
struct Congruence {
    int residue, modulus;
};
inline optional<Congruence> crt(const vector<pair<int, int>>& equations) {
    int x = 0, m = 1;
    for (auto [n, a] : equations) {
        if (n <= 0) throw invalid_argument("non-positive modulus");
        a %= n;
        if (a < 0) a += n;
        if (n > m) swap(a, x), swap(m, n);
        if (m % n == 0) {
            if (x % n != a) return nullopt;
            continue;
        }
        auto [d, u, v] = exgcd(m, n);
        int t = a - x, g = d;
        if (t % g) return nullopt;
        n /= g;
        if (i128(m) * n > LLONG_MAX) throw overflow_error("CRT period");
        int k = (t / g) * u % n;
        if (k < 0) k += n;
        x += m * k;
        m *= n;
    }
    return Congruence{x, m};
}
#endif
