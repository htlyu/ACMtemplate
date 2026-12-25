#ifndef ACM_DATA_STRUCTURE_RANGE_KNAPSACK
#define ACM_DATA_STRUCTURE_RANGE_KNAPSACK
// 离线回答：只用第 l 到 r 件物品、容量 c 的 01 背包最大价值。
inline vector<int> range_knapsack(const vector<pair<int, int>>& items,
                                  const vector<array<int, 3>>& queries)
{
  int n = ssize(items) - 1, W = 1;
  vector<int> ans(queries.size()), all(queries.size());
  iota(all.begin(), all.end(), 0LL);
  for (auto [l, r, c] : queries) W = max(W, c + 1);
  // f 按行存背包表，每行 W 格，第 i 行第 k 格是 f[i * W + k]。
  // 含义：第 i 件到分界线之间的物品，容量 k 时的最大价值。
  // 第 0 行一直全是 0，表示一件物品都没有。
  vector<int> f((n + 1) * W);
  // 在第 from 行的基础上多放第 i 件，得到第 i 行，只算容量 0 到 C。
  // 换题改这里：一件物品怎么转移。
  auto add = [&](int from, int i, int C)
  {
    auto [v, w] = items[i];
    const int* a = &f[from * W];
    int* b = &f[i * W];
    // 容量小于 v 时放不下这件，照抄上一行。
    copy(a, a + min(v, C + 1), b);
    for (int k = v; k <= C; k++) b[k] = max(a[k], a[k - v] + w);
  };
  // 处理物品 l 到 r，q 是完全落在这一段里的询问编号。
  auto solve = [&](auto&& self, int l, int r, const vector<int>& q) -> void
  {
    if (q.empty()) return;
    if (l == r)
    {
      add(0, l, W - 1);
      for (int j : q) ans[j] = f[l * W + queries[j][2]];
      return;
    }
    // 不跨过分界线的询问交给左右两半，跨过的放进 now。
    // lo、hi、C 是跨线询问的最左端、最右端、最大容量，多的不用算。
    int mid = (l + r) / 2, lo = mid + 1, hi = mid, C = 0;
    vector<int> left, right, now;
    for (int j : q)
    {
      auto [x, y, c] = queries[j];
      if (y <= mid) left.push_back(j);
      else if (x > mid) right.push_back(j);
      else
      {
        now.push_back(j);
        lo = min(lo, x), hi = max(hi, y), C = max(C, c);
      }
    }
    // 从分界线分别往左、往右，一件一件加物品。
    for (int i = mid; i >= lo; i--) add(i == mid ? 0 : i + 1, i, C);
    for (int i = mid + 1; i <= hi; i++) add(i == mid + 1 ? 0 : i - 1, i, C);
    // 换题改这里：左边用 k，右边用 c - k，怎么合成答案。
    for (int j : now)
    {
      auto [x, y, c] = queries[j];
      const int *a = &f[x * W], *b = &f[y * W];
      int best = 0;
      for (int k = 0; k <= c; k++) best = max(best, a[k] + b[c - k]);
      ans[j] = best;
    }
    self(self, l, mid, left);
    self(self, mid + 1, r, right);
  };
  solve(solve, 1, n, all);
  return ans;
}
#endif
