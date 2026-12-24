#ifndef ACM_STRING_PREFIX_FUNCTION
#define ACM_STRING_PREFIX_FUNCTION
vector<int> prefix_function(string_view s) {
    vector<int> p(s.size());
    for (size_t i = 1, j = 0; i < s.size();) {
        while (j && s[i] != s[j]) j = p[j - 1];
        if (s[i] == s[j])
            p[i++] = ++j;
        else
            i = s.find(s[0], i + 1);
    }
    return p;
}
#endif

#ifndef ACM_STRING_KMP
#define ACM_STRING_KMP
vector<int> kmp(string_view s, string_view t) {
    if (t.size() > s.size()) return {};
    auto p = prefix_function(t);
    vector<int> ans;
    if (t.empty()) ans.reserve(s.size() + 1);
    for (size_t i = 0, j = 0; i <= s.size() - t.size();) {
        while (j < t.size() && s[i + j] == t[j]) ++j;
        if (j == t.size()) ans.push_back(i);
        if (j) {
            size_t k = p[j - 1];
            i += j - k;
            j = k;
        } else
            i = t.empty() ? i + 1 : s.find(t[0], i + 1);
    }
    return ans;
}
#endif
