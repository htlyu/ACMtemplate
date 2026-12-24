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
