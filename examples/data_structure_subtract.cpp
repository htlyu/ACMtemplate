// 输入 k,q、k 个非负整数和 q 个正数 c。每轮对所有不小于 c 的数减去 c 一次。
// 按初始顺序输出每个数参与减法的次数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 每个人按顺序看费用，买得起就买，返回每人买了几次。
vector<int> purchases(vector<int> a, vector<int> c)
{
  vector<int> link(a.size()), ans(a.size());
  if (c.empty()) return ans;
  // 倒过来放，去掉第 0 项占位。这样剩 r 笔时，下一笔是 c[r-1]。
  ranges::reverse(c);
  c.pop_back();
  // 0 元费用人人都买，先从 c 里删掉。erase 返回删了几个。
  int zero = erase(c, 0), m = ssize(c), top = 0;
  // head[r] 串起还剩 r 笔没看的人，link 是链上的下一个人。
  // link[i] = exchange(head[r], i) 就是把 i 插到这条链的最前面。
  vector<int> head(m + 1);
  for (int i = 1; i < ssize(a); ++i)
  {
    top = max(top, a[i]);
    if (a[i] >= 0) ans[i] = zero, link[i] = exchange(head[m], i);
  }
  // 每轮按最大余额 hi 的一半 b 分：大于 b 的叫大价，其余叫小价。
  // 每人每轮最多付一笔大价，付完余额就不超过 b。
  while (top)
  {
    // q 是已扫过的小价笔数，sum 是它们的总和。
    int hi = exchange(top, 0), b = hi / 2, q = 0, sum = 0;
    // 每项 {need,left,big} 是一个可能停下的地方，need 从小到大。
    // 余额减 sum 不小于门槛 need 才走得到。left 是还剩几笔小价没看。
    // big 为 1 表示刚付了大价，为 0 表示买不起下一笔小价或已看完。
    deque<array<int, 3>> stops(1);
    for (int j = 1; j <= m; ++j)
    {
      int x = c[j - 1];
      if (x <= b)
      {
        // 小价顺手挪到 c 的开头，留给下一轮。
        c[q++] = x;
        sum += x;
        stops.push_front({-sum, q, 0});
      }
      else if (x <= hi)
      {
        // 付得起这笔大价的人会先停在这里，门槛更高的旧项没用了。
        while (stops.back()[0] >= x - sum) stops.pop_back();
        stops.push_back({x - sum, q, 1});
      }
      // 处理还剩 j 笔的人。放回的位置不超过 j，本轮不会再碰到。
      for (int i = exchange(head[j], 0), next; i; i = next)
      {
        next = link[i];
        int r = q;
        // 余额大的人：找门槛不超过 y 的最后一项，直接跳过去。
        // 先看最后一项行不行，不行再二分。
        if (a[i] > b)
        {
          int y = a[i] - sum;
          auto [need, left, big] =
              y >= stops.back()[0]
                  ? stops.back()
                  : *prev(ranges::upper_bound(stops, array{y, inf, inf}));
          a[i] = y - need;
          ans[i] += q - left + big;
          r = left;
        }
        // 再逐笔看最多 12 笔，减少以后的二分。
        for (int low = max(0LL, r - 12); r > low && a[i]; --r)
          if (c[r - 1] <= a[i]) a[i] -= c[r - 1], ++ans[i];
        // 还有钱也还有费用没看的，放到剩 r 笔的链里，下一轮再处理。
        if (r && a[i]) top = max(top, a[i]), link[i] = exchange(head[r], i);
      }
    }
    // 大价以后没人买得起，只留下 q 笔小价。
    m = q;
  }
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int k, q;
  cin >> k >> q;
  vector<int> a(k + 1), c(q + 1);
  for (int i = 1; i <= k; ++i) cin >> a[i];
  for (int i = 1; i <= q; ++i) cin >> c[i];
  auto count = purchases(move(a), move(c));
  for (int i = 1; i <= k; ++i) cout << count[i] << (i == k ? '\n' : ' ');
}
