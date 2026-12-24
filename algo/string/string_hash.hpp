#ifndef ACM_STRING_STRING_HASH
#define ACM_STRING_STRING_HASH
struct StringHash {
    using Hash = array<int, 2>;
    using Row = array<uint32_t, 2>;
    static constexpr Hash mod{1000000007, 1000000009}, base{1109, 3307};
    vector<Row> h, power;
    explicit StringHash(string_view s) : h(s.size() + 1), power(h.size()) {
        power[0] = {1, 1};
        for (int i = 0; i < ssize(s); ++i)
            for (int j : {0, 1}) {
                h[i + 1][j] = (h[i][j] * base[j] + (unsigned char)s[i] + 1) % mod[j];
                power[i + 1][j] = power[i][j] * base[j] % mod[j];
            }
    }
    Hash combine(Hash a, Hash b, int len) const {
        for (int j : {0, 1}) a[j] = (a[j] * power[len][j] + b[j]) % mod[j];
        return a;
    }
    Hash get(int l, int r) const {
        return combine({mod[0] - h[l][0], mod[1] - h[l][1]}, {h[r][0], h[r][1]}, r - l);
    }
};
#endif
