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
