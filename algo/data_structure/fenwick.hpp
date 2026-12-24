#ifndef ACM_DATA_STRUCTURE_FENWICK
#define ACM_DATA_STRUCTURE_FENWICK
template <class T> struct BasicFenwick {
    // 整数在同宽无符号类型里加减，允许中间块越界后抵消。
    using U = conditional_t<signed_integral<T>, make_unsigned<T>, type_identity<T>>::type;
    int n;
    vector<T> bit;
    explicit BasicFenwick(int n) : n(n), bit(n + 1) {}

    void add(int i, T v) {
        assert(1 <= i && i <= n);
        for (; i <= n; i += i & -i) bit[i] += U(v);
    }
    T sum(int i) const {
        U s = 0;
        for (; i > 0; i &= i - 1) s += bit[i];
        return s;
    }
    T sum(int l, int r) const { return l > r ? 0 : U(sum(r)) - sum(l - 1); }
    // 单点值非负，找首个前缀和达到 k 的位置，无解返回 n+1。
    int lower_bound(T k) const {
        int p = 0;
        for (int d = bit_floor((u64)n); d; d >>= 1)
            if (p + d <= n && bit[p + d] < k) k -= bit[p += d];
        return p + 1;
    }
};
using Fenwick = BasicFenwick<int>;
#endif
