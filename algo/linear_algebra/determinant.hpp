#ifndef ACM_LINEAR_ALGEBRA_DETERMINANT
#define ACM_LINEAR_ALGEBRA_DETERMINANT
inline int determinant(vector<vector<int>> a, int mod) {
    assert(mod > 0);
    int n = ssize(a) - 1;
    i128 det = 1 % mod;
    // limit 是不小于 mod² 的模数倍数，单次扣减后至多补一次。
    i128 limit = (i128(1) << 126) / mod * mod;
    vector<i128> v(n + 1);
    for (int j = 1; j <= n; ++j) {
        for (int k = 1; k <= n; ++k) v[k] = limit + a[j][k];
        for (int i = 1; i < j; ++i) {
            v[i] %= mod;
            while (v[i]) {
                if (a[i][i]) {
                    i128 q = v[i] / a[i][i];
                    for (int k = i + 1; k <= n; ++k) {
                        v[k] -= q * a[i][k];
                        v[k] += (v[k] >> 127) & limit;
                    }
                    if (!(v[i] %= a[i][i])) break;
                }
                // 主元变小才交换，之前保留暂存行的非负大余数。
                for (int k = i; k <= n; ++k) v[k] = exchange(a[i][k], v[k] % mod);
                det = -det;
            }
        }
        for (int k = j; k <= n; ++k) a[j][k] = v[k] % mod;
    }
    for (int i = 1; i <= n; ++i) det = det * a[i][i] % mod;
    return det < 0 ? det + mod : det;
}
#endif
