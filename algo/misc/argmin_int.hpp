#ifndef ACM_MISC_ARGMIN_INT
#define ACM_MISC_ARGMIN_INT
inline int argmin_int(int l, int r, auto f) {
    if (l == r) return l;
    // 缓存点 m 距两虚边界为 b 和 a+b，另一探针离它 a 步。
    int a = 1, b = 1;
    while (i128(b) * 2 + a <= i128(r) - l + 1) a = exchange(b, a + b);
    int m = l + (b - 1);
    auto v = f(m);
    while (a) {
        b = exchange(a, b - a);
        if (i128(m) + b <= r) {
            auto t = f(m + b);
            if (b > 0 ? t < v : !(v < t)) {
                m += b, v = std::move(t);
                continue;
            }
        }
        // 探针落败或越界，下一步反向。
        a = -a, b = -b;
    }
    return m;
}
#endif
