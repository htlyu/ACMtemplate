// 动态区间第 k 小。读 n、m、初始数组和 m 条操作，C p v 赋值，Q l r k 查询。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 整体二分：离线回答区间第 k 小，允许中途改单个位置的值。
inline vector<int> parallel_kth(vector<int> a, const vector<array<int, 4>>& ops)
{
  // ops 每项是 o、x、y、k。询问时 o 为 Q，x、y 是两端，求第 k 小。
  // 修改时 x 是位置，y 是新值，k 没用。先把它们翻译成下面的事件。
  // id 为 0：在位置 l 放入（k 为 1）或拿走（k 为 -1）数 r。
  // id 大于 0：第 id 个询问，问第 l 到 r 项的第 k 小。
  // 四项都不超过几百万，用 32 位存，省内存。
  struct E
  {
    int32_t id, l, r, k;
  };
  int n = ssize(a) - 1, m = 0;
  // v 是所有出现过的数，排序去重。事件里的数都换成它在 v 中的下标。
  vector<int> v(a.begin() + 1, a.end());
  for (auto [o, x, y, k] : ops)
    if (o != 'Q') v.push_back(y);
  ranges::sort(v);
  v.erase(unique(v.begin(), v.end()), v.end());
  // rk(x) 查出 x 是 v 中的第几个（从 0 数）。
  auto rk = [&](int x) { return ranges::lower_bound(v, x) - v.begin(); };

  vector<E> e;
  e.reserve(n + 2 * ops.size());
  for (int i = 1; i <= n; ++i)
  {
    a[i] = rk(a[i]);
    e.emplace_back(0, i, a[i], 1);
  }
  // 换题改这里：把每种操作翻译成放入、拿走、询问三种事件。
  for (auto [o, x, y, k] : ops)
  {
    if (o == 'Q') e.emplace_back(++m, x, y, k);
    else
    {
      // 改值就是先拿走旧数，再放入新数。
      e.emplace_back(0, x, a[x], -1);
      a[x] = rk(y);
      e.emplace_back(0, x, a[x], 1);
    }
  }

  // bit 是按位置建的树状数组，数某一段里有几个不超过 mid 的数。
  // 用 32 位存，更快一点。
  vector<int32_t> bit(n + 1);
  auto add = [&](int i, int x)
  {
    for (; i <= n; i += i & -i) bit[i] += x;
  };
  auto sum = [&](int i)
  {
    int s = 0;
    for (; i; i &= i - 1) s += bit[i];
    return s;
  };
  vector<int> ans(m);
  // b 是草稿，分两边时暂存去右边的事件。
  vector<E> b(e.size());
  // 处理 e 的 [s, t)：这些数和这些询问的答案都在 v[l] 到 v[r] 之间。
  auto solve = [&](auto&& self, int s, int t, int l, int r) -> void
  {
    // 最后一个询问之后的放入、拿走没有用，去掉。没有询问就结束。
    while (s < t && !e[t - 1].id) --t;
    if (s == t) return;
    if (l == r)
    {
      for (int i = s; i < t; ++i)
        if (e[i].id) ans[e[i].id - 1] = v[l];
      return;
    }
    int mid = (l + r) / 2, p = s, q = 0;
    // 按时间顺序扫。去左边的原地往前放，去右边的先存进 b。
    for (int i = s; i < t; ++i)
    {
      E x = e[i];
      bool left;
      if (x.id)
      {
        // 范围内有 c 个数在左边。够 k 个就去左边，不够就减掉 c 去右边。
        int c = sum(x.r) - sum(x.l - 1);
        left = x.k <= c;
        if (!left) x.k -= c;
      }
      else
      {
        left = x.r <= mid;
        if (left) add(x.l, x.k);
      }
      if (left) e[p++] = x;
      else b[q++] = x;
    }
    // 把树状数组还原成全 0，只撤销加过的，不能整个清空。
    for (int i = s; i < p; ++i)
      if (!e[i].id) add(e[i].l, -e[i].k);
    copy(b.begin(), b.begin() + q, e.begin() + p);
    self(self, s, p, l, mid);
    self(self, p, t, mid + 1, r);
  };
  solve(solve, 0, ssize(e), 0, ssize(v) - 1);
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  vector<array<int, 4>> ops;
  while (m--)
  {
    char op;
    int x, y, k = 0;
    cin >> op >> x >> y;
    if (op == 'Q') cin >> k;
    ops.push_back({op, x, y, k});
  }
  for (int value : parallel_kth(a, ops)) cout << value << '\n';
}
