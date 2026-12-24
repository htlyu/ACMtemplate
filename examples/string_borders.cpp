// 读 n 行 x,a,b，解码当前符号为 (x+ans) mod n。对每个非空 border（含整串）
// 将 a 乘上该 border 作为后缀的起点权值 b 并累加到 ans，逐行输出，要求中间值可存入 i128。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

struct BorderSeries {
    struct Item {
        int x, w;
        int32_t fail, jump;
    };
    vector<Item> s;
    int longest = -1;
    i128 sum = 0;
    i128 append(int x, int w) {
        if (s.size() >= INT32_MAX) throw length_error("BorderSeries");
        int n = s.size();
        int32_t p = exchange(longest, 0);
        s.push_back({x, w, p, p >= 0 && s[p].x == x ? s[p].jump : p});
        sum += w;
        // 成功时跳过所有同后继的 border。一次失败永久删除一个起点。
        while (p >= 0) {
            auto& a = s[p];
            if (a.x == x) {
                longest = max<int>(longest, p + 1);
                p = a.jump;
            } else {
                sum -= s[n - p].w;
                p = a.fail;
            }
        }
        return sum;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    BorderSeries series;
    i128 ans = 0;
    for (int i = 0; i < n; ++i) {
        int x, a, b;
        cin >> x >> a >> b;
        int symbol = ((ans % n + x) % n + n) % n;
        ans += a * series.append(symbol, b);
        cout << to_decimal(ans) << '\n';
    }
}
