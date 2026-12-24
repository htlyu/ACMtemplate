#ifndef ACM_DATA_STRUCTURE_BLOCK_RMQ
#define ACM_DATA_STRUCTURE_BLOCK_RMQ
struct BlockRmq {
    vector<int> a;
    vector<uint32_t> mask;
    vector<vector<int>> st;

    BlockRmq(vector<int> v) : a(move(v)), mask(a.size()), st(1) {
        uint32_t s = 0;
        for (int i = 1; i < ssize(a); ++i) {
            s <<= 1;
            while (s && a[i - countr_zero(s)] >= a[i]) s &= s - 1;
            mask[i] = s |= 1;
            if (i % 32 == 0) st[0].push_back(inside(i - 31, i));
        }
        int n = st[0].size();
        for (int d = 1, k = 1; 2 * d <= n; d *= 2, ++k) {
            auto& t = st.emplace_back(n - 2 * d + 1);
            auto& p = st[k - 1];
            for (int i = 0; i < ssize(t); ++i) t[i] = min(p[i], p[i + d]);
        }
    }

    int inside(int l, int r) const { return a[l + countl_zero(mask[r] << (31 - r + l))]; }
    int query(int l, int r) const {
        if (r - l < 32) return inside(l, r);
        int x = (l - 1) / 32 + 1, y = (r - 1) / 32;
        int ans = min(inside(l, l + 31), inside(r - 31, r));
        if (x >= y) return ans;
        int k = bit_width((u64)(y - x)) - 1;
        return min({ans, st[k][x], st[k][y - (1LL << k)]});
    }
};
#endif

#ifndef ACM_STRING_SUFFIX_ARRAY
#define ACM_STRING_SUFFIX_ARRAY
vector<int> suffix_array(string_view s) {
    int n = s.size();
    if (n > UINT32_MAX) throw length_error("suffix_array");
    vector<uint32_t> sa(n);
    {
        vector<uint32_t> r(n), t(n), h(max(n, 256LL));
        for (int i = 0; i < n; ++i) ++h[r[i] = (unsigned char)s[i]];
        partial_sum(h.begin(), h.begin() + 256, h.begin());
        for (int i = 0; i < n; ++i) sa[--h[r[i]]] = i;

        for (int k = 1; k < n; k *= 2) {
            auto put = [&](int x) { t[h[r[x]]++] = x; };
            for (int i = n - k; i < n; ++i) put(i);
            for (int x : sa)
                if (x >= k) put(x - k);
            if (t == sa) break;
            sa.swap(t);
            int m = 0;
            h[0] = t[sa[0]] = 0;
            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];
                if (r[x] != r[y] || x + k == n || r[x + k] != r[y + k]) h[++m] = i;
                t[y] = m;
            }
            if (m + 1 == n) break;
            r.swap(t);
        }
    }
    return {sa.begin(), sa.end()};
}
#endif

#ifndef ACM_STRING_KASAI
#define ACM_STRING_KASAI
vector<int> kasai(string_view s, auto& rank, vector<int> sa) {
    int n = s.size();
    rank.resize(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    if (n) sa[0] = 0;
    for (int i = 0, h = 0; i < n; ++i) {
        int r = rank[i] + 1;
        if (r == n) continue;
        while (i + h < n && s[i + h] == s[sa[r] + h]) ++h;
        sa[r] = h;
        if (h) --h;
    }
    return sa;
}
#endif

#ifndef ACM_STRING_SUFFIX_LCP
#define ACM_STRING_SUFFIX_LCP
struct SuffixLcp {
    string data;
    vector<uint32_t> rank;
    BlockRmq rmq;
    explicit SuffixLcp(string_view s) : data(s), rmq(kasai(s, rank, suffix_array(s))) {}

    int lcp(int i, int j) const {
        int n = rank.size();
        if (i == j) return n - i;
        if (i == n || j == n || data[i] != data[j]) return 0;
        int x = rank[i], y = rank[j];
        return rmq.query(min(x, y) + 1, max(x, y));
    }

    int compare(int l1, int r1, int l2, int r2) const {
        int a = r1 - l1, b = r2 - l2;
        if (min(a, b) && data[l1] != data[l2])
            return (unsigned char)data[l1] < (unsigned char)data[l2] ? -1 : 1;
        if (lcp(l1, l2) >= min(a, b)) return (a > b) - (a < b);
        return rank[l1] < rank[l2] ? -1 : 1;
    }
};
#endif
