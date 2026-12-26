// 读 n,q、长度为 n 的数组和 q 个闭区间 [l,r]。
// 逐行输出询问区间内所有非空子数组的最小值之和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 对每个询问 [l,r]，求其中所有子数组的最小值之和。
inline vector<int> subarray_minimum_sums(const vector<int>& a,
                                         const vector<pair<int, int>>& queries)
{
  int n = ssize(a) - 1;
  // head[r] 是右端为 r 的询问链表头。up[i] 用法见下面的单调栈。
  vector<int> head(n + 1, -1), up(n + 1), ans(queries.size());
  // 询问还没回答时，ans[i] 借来存链表里的下一个询问。
  for (int i = 0; i < ssize(queries); ++i) ans[i] = exchange(head[queries[i].second], i);
  // pre[i] 是 [1,i] 内所有子数组的最小值之和，suf[i] 是 [i,n] 内的。
  // 各部分贡献相消前可能溢出。只保留低 64 位，返回的答案仍为有符号数。
  vector<u64> pre(n + 2), suf(n + 2);
  // 先从右往左算 suf，再从左往右算 pre，并顺便回答询问。
  for (int d : {-1, 1})
  {
    auto& s = d == 1 ? pre : suf;
    int end = d == 1 ? 0 : n + 1;
    for (int i = end + d; i >= 1 && i <= n; i += d)
    {
      int j = i - d;
      // 单调栈：i 在栈里时，up[i] 是栈中压在它下面的位置。
      // 被 i 弹出后，up 改为指向 i，表示 i 处的值不比它大。
      while (j != end && a[j] >= a[i]) j = exchange(up[j], i);
      up[i] = j;
      // 加上以 i 为一端的子数组：没碰到 j 的，最小值是 a[i]。
      // 碰到 j 的，最小值与以 j 为一端时相同。
      s[i] = s[i - d] + (u64)a[i] * abs(i - j);
      if (j != end) s[i] += s[j] - s[j - d];
      if (d < 0) continue;
      for (int k = head[i], next; k >= 0; k = next)
      {
        next = ans[k];
        // 找最小值的位置 p。j<l 时 i 就是，否则从 l 沿 up 往右跳，
        // 跳到还在栈里的位置为止，边跳边把路缩短。
        int l = queries[k].first, p = j < l ? i : l;
        while (up[p] > p) p = exchange(up[p], max(up[p], up[up[p]]));
        // p 左边有 x 个数，右边有 y 个数。子数组分三部分：
        // 全在 p 左边的，全在 p 右边的，跨过 p 的。
        int x = p - l, y = i - p;
        u64 left = suf[l] - suf[p] - x * (suf[p] - suf[p + 1]);
        u64 right = pre[i] - pre[p] - y * (pre[p] - pre[p - 1]);
        ans[k] = left + right + (u64)a[p] * (x + 1) * (y + 1);
      }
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
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  vector<pair<int, int>> queries(q);
  for (auto& [l, r] : queries) cin >> l >> r;
  for (auto x : subarray_minimum_sums(a, queries)) cout << x << '\n';
}
