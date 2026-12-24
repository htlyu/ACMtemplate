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
