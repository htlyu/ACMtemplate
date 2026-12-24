#ifndef ACM_STRING_Z_FUNCTION
#define ACM_STRING_Z_FUNCTION
vector<int> z_function(string_view s, optional<string_view> t = {}) {
    auto p = t.value_or(s);
    int n = s.size(), m = p.size();
    vector<int> z(n);
    if (p.empty()) return z;
    for (int i = 0, b = 0, l = 0, r = 0; i < n; ++i) {
        if (s[i] != p[0]) continue;
        // 首字节连续匹配 k 次。文本段多出的起点只能匹配 k。
        int k = 1;
        while (k < min(m, n - i) && s[i + k] == p[0] && p[k] == p[0]) ++k;
        while (i + k < n && s[i + k] == p[0]) z[i++] = k;
        int j = i + k < r ? min(r - i, z[b + i - l]) : k;
        if (!i && !t) j = n;
        while (j < m && i + j < n && s[i + j] == p[j]) ++j;
        if (j > z[b])
            b = i, r = 0;
        else if (i + j > r)
            l = i, r = i + j;
        z[i] = j;
        while (--k) z[++i] = k;
    }
    return z;
}
#endif
