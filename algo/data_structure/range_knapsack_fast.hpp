#ifndef ACM_DATA_STRUCTURE_RANGE_KNAPSACK_FAST
#define ACM_DATA_STRUCTURE_RANGE_KNAPSACK_FAST
namespace fast
{
// 离线回答：只用第 l 到 r 件物品、容量 c 的 01 背包最大价值。
inline vector<int> range_knapsack(const vector<pair<int, int>>& items,
                                  const vector<array<int, 3>>& queries)
{
  // cap 是真正要做背包的最大容量，high 是有体积的物品里最大价值。
  // 询问按中心分组，head[m] 是中心为 m 的第一个询问，没有为 -1。
  int n = ssize(items) - 1, cap = 0, high = 0;
  vector<int> ans(queries.size()), head(n + 1, -1);
  // V、W 是体积和价值的前缀和，free 是零体积物品的总价值。
  vector<int> V(n + 1), W(n + 1);
  int free = 0;
  for (int i = 1; i <= n; i++)
  {
    auto [v, w] = items[i];
    // 价值不是正数的物品不会选，当成空物品。
    if (w <= 0) v = w = 0;
    V[i] = V[i - 1] + v, W[i] = W[i - 1] + w;
    high = max(high, v ? w : 0), free += v ? 0 : w;
  }
  for (int j = 0; j < ssize(queries); j++)
  {
    auto [l, r, c] = queries[j];
    // 全都装得下就全拿。只有一件又装不下，答案保持 0。
    if (V[r] - V[l - 1] <= c) ans[j] = W[r] - W[l - 1];
    else if (l < r)
    {
      // l-1 和 r 的二进制最高不同位决定中心 m，且 l ≤ m ≤ r。
      // 同组询问用 ans 串成链表，ans[j] 暂存下一个询问。
      cap = max(cap, c);
      int m = r & -bit_floor(u64((l - 1) ^ r));
      ans[j] = exchange(head[m], j);
    }
  }
  // 第 i 行指从中心一直放到第 i 件物品时的背包表。
  // need[i] 是这一行要算几格，keep[i] 是其中要保存几格。
  // at[i] 是保存下来的第 i 行在 g 里的开头。
  // vol[i] 是第 i 件到中心的总体积，不含中心。
  // first[i] 是端点为 i 的第一个询问，没有为 -1。
  vector<int> need(n + 1), keep(n + 1), at(n + 1), vol(n + 1), first(n + 1, -1);
  // T 是背包表里数值的类型，数值够小就用 32 位省空间。
  auto solve = [&]<class T>(T)
  {
    // f 是当前的一行背包，g 存一侧需要留下的各行。
    vector<T> f, g;
    for (int m = 1; m <= n; m++)
    {
      if (head[m] < 0) continue;
      // 找出这一组的最左、最右端点。need 先只记端点要几格，其余是 0。
      int lo = m, hi = m;
      for (int j = head[m]; j >= 0; j = ans[j])
      {
        auto [l, r, c] = queries[j];
        lo = min(lo, l), hi = max(hi, r);
        for (int x : {l, m, r}) need[x] = max(need[x], c + 1);
      }
      // d 为 -1 是中心左侧，为 1 是右侧。两侧都从外往里走。
      // 只有询问端点那行要保存。外面的行由里面的行接着算出来，
      // 所以里面的 need 不能比外面的小，most 是目前最大的 need。
      // total 是两侧各要保存多少格。
      int total[2]{};
      for (int d : {-1, 1})
        for (int i = d > 0 ? hi : lo, most = 0; i != m; i -= d)
        {
          vol[i] = d > 0 ? V[i] - V[m] : V[m - 1] - V[i - 1];
          keep[i] = min(need[i], vol[i] + 1);
          total[d > 0] += keep[i];
          need[i] = most = max(most, need[i]);
        }
      // 保存总格数较少的那一侧 dir，另一侧边算边回答。
      int dir = total[0] < total[1] ? -1 : 1;
      g.resize(min(total[0], total[1]));
      // 把这组询问改挂到边算边答那侧的端点上，仍用 ans 串起来。
      for (int j = head[m], next; j >= 0; j = next)
      {
        int i = queries[j][dir < 0];
        next = ans[j];
        ans[j] = exchange(first[i], j);
      }
      for (int d : {dir, -dir})
      {
        // 先算保存侧，不含中心；再算另一侧，从中心物品开始。
        auto p = g.begin();
        f.assign(need[m], 0);
        for (int i = d == dir ? m + d : m; i != (d > 0 ? hi : lo) + d; i += d)
        {
          auto [v, w] = items[i];
          // 01 背包，容量从大到小，保证每件最多用一次。
          for (int k = need[i] - 1; w > 0 && k >= v; k--)
            f[k] = max<T>(f[k], f[k - v] + w);
          // 这一行算完了，清零留给下一组用。
          need[i] = 0;
          if (d == dir)
          {
            at[i] = p - g.begin();
            p = copy_n(f.begin(), keep[i], p);
            continue;
          }
          for (int j = exchange(first[i], -1); j >= 0;)
          {
            // x 是保存侧的端点。当前侧分到容量 k，保存侧分到 c-k，
            // 所以保存侧那一格是 g[z - k]。
            // [a, b] 是有用的 k：保存侧最多装 vol[x]，当前侧最多装下
            // 从 i 到中心的全部物品，再往外不会更好。
            auto [l, r, c] = queries[j];
            int x = dir > 0 ? r : l, best = f[c], z = at[x] + c;
            int a = max(0LL, c - vol[x]), b = min(c, V[max(i, m)] - V[min(i, m) - 1]);
            // 当前侧只有中心物品时，比较 a 和 b 就够了。
            if (x != m && i == m) best = f[b] + g[z - b], b = a;
            // x 等于 m 说明保存侧没有物品，f[c] 就是答案。
            for (int k = a; x != m && k <= b; k++) best = max<int>(best, f[k] + g[z - k]);
            // 写入答案，同时取出原来暂存的下一个询问。
            j = exchange(ans[j], best);
          }
        }
      }
    }
    return std::move(ans);
  };
  return free + cap * high <= UINT32_MAX ? solve(uint32_t{}) : solve(0LL);
}
} // namespace fast
#endif
