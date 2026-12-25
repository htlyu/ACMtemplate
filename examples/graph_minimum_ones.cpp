// 读 n m 和 m 个限制 (l,r,k)，要求区间 [l,r] 至少有 k 个 1。
// 输出满足所有限制且 1 最少的长度 n 二进制序列，无解输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 每条要求 {l,r,k}：第 l 到 r 位至少有 k 个 1。求 1 最少的序列。
inline optional<vector<int>> minimum_ones(int n, const vector<array<int, 3>>& limits)
{
  // 先用 a[r] 存右端点为 r 的第一条要求，next 串起其余的。
  vector<int> a(n + 1), next(limits.size() + 1);
  for (int i = 1; i <= ssize(limits); ++i)
  {
    auto [l, r, k] = limits[i - 1];
    if (k > r - l + 1) return nullopt;
    if (k > 0) next[i] = exchange(a[r], i);
  }
  // 从左往右，每位先填 0。a[1..t] 改存所有 0 的位置，t 是个数。
  // t 不超过 r，而 a[r] 已先取出，所以不会盖掉没处理的要求。
  int t = 0;
  for (int r = 1; r <= n; ++r)
  {
    int i = a[r];
    a[++t] = r;
    for (; i; i = next[i])
    {
      int l = limits[i - 1][0], k = limits[i - 1][2];
      // 区间内最多容许 cap 个 0。倒数第 cap+1 个 0 还在区间里，
      // 就说明 0 太多，把最右边的 0 改成 1，也就是弹出栈顶。
      int cap = r - l + 1 - k;
      while (t > cap && a[t - cap] >= l) --t;
    }
  }
  // 从右往左还原：r 是栈顶记着的位置就填 0，否则填 1。
  for (int r = n; r; --r)
  {
    a[r] = a[t] != r;
    if (!a[r]) --t;
  }
  return a;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vector<array<int, 3>> limits(m);
  for (auto& [l, r, k] : limits) cin >> l >> r >> k;
  auto a = minimum_ones(n, limits);
  if (!a)
  {
    cout << "-1\n";
    return 0;
  }
  for (int i = 1; i <= n; ++i) cout << (*a)[i] << ' ';
  cout << '\n';
}
