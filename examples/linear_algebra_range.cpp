// 读 n、q、非负数组和 q 个闭区间。每个区间任选若干元素，输出最大异或和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 一次读入所有询问，求每个区间里选若干个数的最大异或值。
inline vector<u64> range_xor_max(const vector<u64>& a,
                                 const vector<pair<int, int>>& queries)
{
  int n = ssize(a) - 1, q = ssize(queries);
  // 右端相同的询问串成一条链：head[r] 是第一条，nxt[i] 是 i 的下一条，
  // −1 表示没有了。
  vector<int> head(n + 1, -1), nxt(q);
  for (int i = 0; i < q; ++i)
  {
    int r = queries[i].second;
    nxt[i] = head[r];
    head[r] = i;
  }
  // p[b] 是最高位为 b 的那一行，0 表示空。
  // pos[b] 是拼出这一行用到的最早下标，空行是 0，询问时不会选中。
  array<u64, 64> p{};
  array<int, 64> pos{};
  vector<u64> ans(q);
  for (int r = 1; r <= n; ++r)
  {
    // 插入 a[r]，b 是 x 当前的最高位。
    u64 x = a[r];
    int t = r;
    while (x)
    {
      int b = bit_width(x) - 1;
      if (!p[b])
      {
        p[b] = x;
        pos[b] = t;
        break;
      }
      // 下标更靠右的留在这一行，较旧的异或后继续往低位放。
      if (pos[b] < t)
      {
        swap(p[b], x);
        swap(pos[b], t);
      }
      x ^= p[b];
    }
    // 回答右端是 r 的询问，只用下标不小于 l 的行。
    for (int i = head[r]; i >= 0; i = nxt[i])
    {
      int l = queries[i].first;
      // 换题改这里：从高位到低位，异或后变大就异或。
      u64 res = 0;
      for (int b = 63; b >= 0; --b)
        if (pos[b] >= l) res = max(res, res ^ p[b]);
      ans[i] = res;
    }
  }
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, q;
  cin >> n >> q;
  vector<u64> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  vector<pair<int, int>> queries(q);
  for (auto& [l, r] : queries) cin >> l >> r;
  for (u64 x : range_xor_max(a, queries)) cout << x << '\n';
}
