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

#ifndef ACM_STRING_SUFFIX_INFO
#define ACM_STRING_SUFFIX_INFO
struct SuffixArray {
    vector<int> sa, rank, height;
    explicit SuffixArray(string_view s, vector<int> order = {})
        : sa(order.empty() ? suffix_array(s) : move(order)), height(kasai(s, rank, sa)) {}

    i128 distinct() const {
        i128 n = sa.size();
        return n * (n + 1) / 2 - accumulate(height.begin(), height.end(), i128{});
    }
};
#endif
