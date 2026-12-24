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

#ifndef ACM_MATH_SIEVE
#define ACM_MATH_SIEVE
template <class T> struct PrimeTable {
    vector<T> min_prime, primes;
    explicit PrimeTable(int n) : min_prime(n + 1) {
        assert(n >= 0 && n <= numeric_limits<T>::max());
        if (n >= 2) primes.push_back(2);
        for (int i = 2; i <= n; i += 2) min_prime[i] = 2;
        for (int x = 3; x <= n; x += 2) {
            if (!min_prime[x]) primes.push_back(min_prime[x] = x);
            if (x > n / 3) continue;
            for (int i = 1;; i++) {
                int p = primes[i];
                if (p > n / x) break;
                min_prime[x * p] = p;
                if (p == min_prime[x]) break;
            }
        }
    }
    vector<int> factors(int x) const {
        assert(x > 0 && x < ssize(min_prime));
        int f[63], k = 0;
        while (int p = min_prime[x]) f[k++] = p, x /= p;
        return {f, f + k};
    }
    vector<int> divisors(int x) const { return divisors_from_factors(factors(x)); }
};
using Sieve = PrimeTable<int32_t>;
#endif
