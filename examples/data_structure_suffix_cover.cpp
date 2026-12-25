// 输入 n,q、数组和 q 个 l r x y。g(i,j) 为含 [i,j] 全部不同值的最短后缀左端点。
// i>j 时 g 为 0，输出 i 在 [l,r] 且 j 在 [x,y] 时 g 之和。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 在 [i,j] 末尾截最短的一段，使它含有 [i,j] 里的每种值。
// g(i,j) 是这一段的左端点，i > j 时算 0。
// 每问 (l,r,x,y) 求 i 在 [l,r]、j 在 [x,y] 内的 g 之和。
inline vector<int> suffix_cover_sums(const vector<int>& a,
                                     const vector<array<int, 4>>& qs)
{
  int n = a.size() - 1, q = qs.size();
  if (!q) return {};
  // 先让 pre[i] 等于与 a[i] 同值的上一个位置，没有则为 0。
  vector<int> pre(n + 1);
  auto [lo, hi] = minmax_element(a.begin() + 1, a.end());
  // 值的跨度不大就直接当下标用，last 存每种值最后出现的位置。
  if (*hi - *lo <= n)
  {
    vector<int> last(n + 1);
    for (int i = 1; i <= n; ++i) pre[i] = exchange(last[a[i] - *lo], i);
  }
  // 否则把位置按值排序，同值的位置就挨在一起。
  else
  {
    vector<int> order(n);
    iota(order.begin(), order.end(), 1);
    ranges::sort(order, [&](int i, int j) { return pair{a[i], i} < pair{a[j], j}; });
    for (int i = 1; i < n; ++i)
    {
      int u = order[i - 1], v = order[i];
      if (a[u] == a[v]) pre[v] = u;
    }
  }
  // 终点为 j 的所有 g(i,j) 叫第 j 列。
  // 一问拆成两次：前 y 列的和，减去前 x-1 列的和。
  // 第 e 问拆成 2e（加）和 2e+1（减），挂在要回答它的那一列。
  // head[j] 是第 j 列的第一个，link 指向同一列的下一个，-1 表示没有。
  vector<int> head(n + 1, -1), link(2 * q);
  for (int i = 0; i < 2 * q; ++i)
  {
    auto [l, r, x, y] = qs[i / 2];
    link[i] = exchange(head[i & 1 ? x - 1 : y], i);
  }
  // 扫过第 j 列以后，pre[j]、next[j] 改存 j 在链表里的左右邻居。
  vector<int> ans(q), next(n + 1);
  // 树状数组，每格存四个系数，含义见下面的式子。
  vector<array<int, 4>> bit(n + 1);
  // 先当作 g(i,j) = i，再累计多出来的部分。
  // change 是当前这一列多出的总量，total 是前 j 列多出的总量。
  int change = 0, total = 0;

  for (int j = 1; j <= n; ++j)
  {
    // 链上是每种值到第 j 列为止最后出现的位置，从左到右排。
    // 接入 j，它左边紧挨着 j-1。再删掉同值的旧位置 o。
    int o = pre[j];
    pre[j] = j - 1;
    next[j - 1] = j;
    if (o)
    {
      // p、k 是 o 的左右邻居。i 在 [p+1,o] 内的答案由 o 变成 k。
      int p = pre[o], k = next[o];
      change += (o - p) * (k - o);
      next[p] = k;
      pre[k] = p;
      // 从第 j 列起，这一段每项加 k-o。
      // 拆成 p 右边的每项都加 k-o，o 右边的每项再减回去。
      // 每项从第 j 列起加 d，前 J 列里 x 右边到 m 为止共多出
      // d(m-x)(J-j+1) = d·mJ - dx·J - d(j-1)·m + dx(j-1)。
      // 四个系数 d、dx、d(j-1)、dx(j-1) 只和修改有关，分别累加。
      for (int x : {p, o})
      {
        int d = x == p ? k - o : o - k;
        for (int i = x + 1; i <= n; i += i & -i)
        {
          auto& [c1, c2, c3, c4] = bit[i];
          c1 += d;
          c2 += d * x;
          c3 += d * (j - 1);
          c4 += d * x * (j - 1);
        }
      }
    }
    total += change;
    // 求左端点不超过 m、终点不超过 j 的所有 g 之和。
    auto sum = [&](int m)
    {
      // z 是当作 g(i,j) = i 时的和，w 是有效的左端点个数。
      // 左端点 i 能配 j-i+1 个终点，z 就是 i(j-i+1) 从 1 加到 w。
      int w = min(m, j), z = w * (w + 1) / 2 * (3 * j + 2 - 2 * w) / 3;
      if (m >= j) return z + total;
      // 还没有任何增量，不用查树状数组。
      if (!change) return z;
      for (int i = m; i; i -= i & -i)
      {
        auto [c1, c2, c3, c4] = bit[i];
        z += (c1 * m - c2) * j - c3 * m + c4;
      }
      return z;
    };
    // 回答挂在这一列的询问，奇数号是要减去的那一半。
    for (int e = head[j]; e >= 0; e = link[e])
    {
      auto [l, r, x, y] = qs[e / 2];
      ans[e / 2] += (e & 1 ? -1 : 1) * (sum(r) - sum(l - 1));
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
  vector<array<int, 4>> queries(q);
  for (auto& [l, r, x, y] : queries) cin >> l >> r >> x >> y;
  for (auto ans : suffix_cover_sums(a, queries)) cout << ans << '\n';
}
