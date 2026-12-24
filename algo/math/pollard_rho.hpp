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

#ifndef ACM_MATH_POLLARD_RHO
#define ACM_MATH_POLLARD_RHO
// 原模板的 Miller–Rabin 与 Pollard Rho，仅处理有符号 64 位竞赛整数。
struct PollardRho {
    mt19937_64 rng;
    explicit PollardRho(u64 seed = chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {}

    static int power(i128 x, int k, int mod) {
        int ans = 1;
        while (k) {
            if (k & 1) ans = ans * x % mod;
            x = x * x % mod;
            k >>= 1;
        }
        return ans;
    }

    static bool is_prime(int n) {
        if (n == 2) return true;
        if (n < 2 || n % 2 == 0) return false;
        constexpr int bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
        int d = n - 1, k = 0;
        while (d % 2 == 0) d /= 2, ++k;
        for (int a : bases) {
            if (a % n == 0) continue;
            int x = power(a, d, n);
            if (x == 1 || x == n - 1) continue;
            for (int j = 1; j < k && x != n - 1; ++j) x = static_cast<i128>(x) * x % n;
            if (x != n - 1) return false;
        }
        return true;
    }

    vector<int> factors(int n) {
        if (n < 1) throw invalid_argument("positive integer required");
        vector<int> result;
        auto split = [&](auto&& self, int x) -> void {
            if (x == 1) return;
            if (is_prime(x)) {
                result.push_back(x);
                return;
            }
            int d = x;
            while (d == x) d = divisor(x);
            self(self, d);
            self(self, x / d);
        };
        split(split, n);
        ranges::sort(result);
        return result;
    }
    vector<int> divisors(int n) { return divisors_from_factors(factors(n)); }

    int divisor(int n) {
        if (n % 2 == 0) return 2;
        int c = uniform_int_distribution<int>(1, n - 1)(rng);
        int x = 0;
        for (int k = 1; k <= n;) {
            int y = x, s = 1;
            for (int i = 1; i <= k; ++i) {
                x = (static_cast<i128>(x) * x + c) % n;
                s = static_cast<i128>(s) * abs(x - y) % n;
                if (i % 127 == 0 || i == k) {
                    int d = gcd(s, n);
                    if (d > 1) return d;
                }
            }
            if (k > n / 2) break;
            k *= 2;
        }
        return n;
    }
};
#endif
