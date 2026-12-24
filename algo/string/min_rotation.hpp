#ifndef ACM_STRING_MIN_ROTATION
#define ACM_STRING_MIN_ROTATION
int min_rotation(string_view s) {
    int n = s.size(), i = 0, j = 1;
    // j 前只有 i 未被排除。i 的尾部全部相等时，i 再败将排除全部起点。
    for (int k = 0; j < n && i + k < n;) {
        int t = j + k;
        unsigned char a = s[i + k], b = s[t < n ? t : t - n];
        if (a == b) {
            ++k;
            continue;
        }
        if (a > b)
            i = max(i + k + 1, j), j = i + 1;
        else
            j += k + 1;
        k = 0;
    }
    return i;
}
#endif
