// 读 n 和小写字符串，输出由两个相同的非空偶回文串拼成的最长子串长度。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 只需偶回文。若未越过最右界，镜像处已有同一回文。
inline int longest_double_palindrome(string_view s) {
    int n = s.size(), best = 0;
    vector<int> a(n);
    for (int i = 1, c = 0, r = 0; i + best < n; ++i) {
        int k = i < r ? min(a[2 * c - i], r - i) : 0;
        while (i > k && i + k < n && s[i - k - 1] == s[i + k]) {
            ++k;
            if (!(k & 1) && a[i - k / 2] >= k / 2) best = max(best, k);
        }
        a[i] = k;
        if (i + k > r) c = i, r = i + k;
    }
    return 2 * best;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;
    cout << longest_double_palindrome(s) << '\n';
}
