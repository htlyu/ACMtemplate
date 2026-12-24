// 读 n、点权以及节点 2..n 的父节点。每棵子树将点权加上到子树根的距离，
// 对增量后的值求异或，再输出所有子树答案的和。每个加法结果须小于 2^32。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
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

// 子树内 a[v]+dist(u,v) 的异或和，边长为一。
template <int Bits = 64>
vector<u64> subtree_distance_xor(const vector<int>& p, const vector<u64>& a) {
    static_assert(1 <= Bits && Bits <= 64);
    constexpr u64 mask = ~0ULL >> (64 - Bits);
    vector<conditional_t<Bits <= 32, unsigned, u64>> t;
    vector<u64> ans(max<int>(1, ssize(p)));
    // t[r] 第 k 位存低 k 位为 r 的键的个数奇偶。相同余数一次处理。
    auto parity = [&](u64 x, bool add = false) {
        u64 s = 0;
        for (u64 z = x, m = mask; m && (x ^ z) < t.size(); z &= z - 1) {
            u64 b = (z ^ (z - 1)) & m;
            auto& r = t[x ^ z];
            if (add) r ^= b;
            s |= r & b;
            m ^= b;
        }
        return s;
    };
    // 已接入点暂存 DFS 后继。沿父链补齐缺点，倒序插到父亲紧后。
    ans[0] = ans.size();
    for (int i = 1; i < ssize(p); ++i) {
        int v = 0;
        for (int u = i; !ans[u]; u = p[u]) ans[u] = exchange(v, u);
        while (v) v = exchange(ans[v], exchange(ans[p[v]], v));
    }
    size_t h = 0;
    for (int u = exchange(ans[0], 0), v; u < ssize(ans); u = v) {
        v = exchange(ans[u], 0);
        int stop = v < ssize(ans) ? p[v] : 0;
        if (u == stop) ans[u] = parity(h++);
        while (u != stop) {
            t.resize(min<size_t>(h, 1ULL << (Bits - 1)));
            ans[u] ^= a[u] & mask;
            parity(a[u] + h, true);
            if (p[u]) ans[p[u]] ^= ans[u];
            u = p[u];
            if (u != stop) ans[u] ^= parity(--h);
        }
    }
    return ans;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<u64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<int> p(n + 1);
    for (int i = 2; i <= n; ++i) cin >> p[i];
    auto ans = subtree_distance_xor<32>(p, a);
    cout << to_decimal(accumulate(ans.begin(), ans.end(), i128{})) << '\n';
}
