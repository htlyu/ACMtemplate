#ifndef ACM_STRING_SAIS
#define ACM_STRING_SAIS
vector<int> sais_order(const auto& s, int sigma) {
    int n = s.size();
    if (!n) return {};
    vector<int> sa(n), b(sigma + 1), v;
    vector<char> t(n);
    v.reserve(n / 2);
    for (int i = n - 2; i >= 0; --i) {
        t[i] = s[i] == s[i + 1] ? t[i + 1] : s[i] < s[i + 1];
        if (!t[i] && t[i + 1]) {
            t[i + 1] = 2;
            v.push_back(i + 1);
        }
    }
    for (int x : s) ++b[x + 1];
    partial_sum(b.begin(), b.end(), b.begin());
    auto induce = [&] {
        auto p = b;
        for (int x : views::reverse(v)) sa[--p[s[x] + 1]] = x;
        p = b;
        sa[p[s[n - 1]]++] = n - 1;
        for (int x : sa)
            if (x && !t[x - 1]) sa[p[s[x - 1]]++] = x - 1;
        p = b;
        for (int x : views::reverse(sa))
            if (x && t[x - 1]) sa[--p[s[x - 1] + 1]] = x - 1;
    };
    induce();
    int m = 0;
    for (int x : sa)
        if (t[x] == 2) v[m++] = x;
    if (ranges::is_sorted(v, {}, [&](int x) { return pair{s[x], -x}; })) return sa;
    auto same = [&](int a, int b) {
        if (s[a] != s[b]) return false;
        while (++a < n && ++b < n && s[a] == s[b] && t[a] == t[b])
            if (t[a] == 2) return true;
        return false;
    };
    int k = 0;
    for (int i = 0; i < m; ++i) {
        if (!i || !same(v[i - 1], v[i])) ++k;
        sa[v[i]] = k - 1;
    }
    if (k < m) {
        for (int i = 1, j = 0; i < n; ++i)
            if (t[i] == 2) {
                v[j] = sa[i];
                sa[j++] = i;
            }
        v = sais_order(v, k);
        for (int& x : v) x = sa[x];
    }
    fill(sa.begin(), sa.end(), 0);
    induce();
    return sa;
}

vector<int> sais(string_view s) {
    return sais_order(span((const unsigned char*)s.data(), s.size()), 256);
}
#endif
