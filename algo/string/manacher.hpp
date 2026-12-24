#ifndef ACM_STRING_MANACHER
#define ACM_STRING_MANACHER
struct Manacher {
    // len[l+r] 是中心与 [l,r) 相同的最长回文长度。
    vector<int> len;
    explicit Manacher(string_view s) : len(2 * s.size() + 1) {
        int n = 2 * s.size();
        for (int i = 1, c = 0, r = 0; i < n; ++i) {
            int k = i < r ? min(len[2 * c - i], r - i) : i % 2;
            while (k < i && i + k < n && s[(i - k) / 2 - 1] == s[(i + k) / 2]) k += 2;
            len[i] = k;
            if (i + k > r) c = i, r = i + k;
        }
    }
    bool palindrome(int l, int r) const { return len[l + r] >= r - l; }
};
#endif
