#ifndef ACM_MATH_DIVISORS
#define ACM_MATH_DIVISORS
inline vector<int> divisors_from_factors(const vector<int>& factors) {
    auto fill = [&](int* d) {
        int n = 1, b = 0, p = 0;
        for (int x : factors) {
            if (x != p) p = x, b = n;
            if (d)
                for (int j = n; j < n + b; ++j) d[j] = d[j - b] * x;
            n += b;
        }
        return n;
    };
    vector<int> d(fill(nullptr));
    d[0] = 1;
    fill(d.data());
    return d;
}
#endif
