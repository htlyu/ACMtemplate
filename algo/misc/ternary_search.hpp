#ifndef ACM_MISC_TERNARY_SEARCH
#define ACM_MISC_TERNARY_SEARCH
inline long double argmax_real(long double l, long double r, auto f) {
    const long double p = (sqrtl(5) - 1) / 2;
    long double x = lerp(l, r, 1 - p), y = lerp(l, r, p);
    auto a = f(x), b = f(y);
    for (int it = 0; it < 136 && x < y; ++it) {
        if (a < b)
            l = x, x = y, a = b, b = f(y = lerp(l, r, p));
        else
            r = y, y = x, b = a, a = f(x = lerp(l, r, 1 - p));
    }
    return midpoint(l, r);
}
#endif
