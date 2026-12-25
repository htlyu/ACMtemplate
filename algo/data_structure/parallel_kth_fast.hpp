#ifndef ACM_DATA_STRUCTURE_PARALLEL_KTH_FAST
#define ACM_DATA_STRUCTURE_PARALLEL_KTH_FAST
namespace fast
{
// 整体二分：离线回答区间第 k 小，允许中途改单个位置的值。
// 每写入一次值就占一个槽，同一位置的槽挨在一起。
inline vector<int> parallel_kth(const vector<int>& a, const vector<array<int, 4>>& ops)
{
  struct E
  {
    // 槽：x 为 1 表示一开始就生效，y 是数值，j 为 -1。
    // 修改：第 x 个槽的生效数加上 y（1 或 -1），j 为 -1。
    // 询问：查第 x+1 到 y 个槽，j 是第几个询问。
    // x 和 j 用 32 位存，省内存也更快。
    int32_t x, j;
    int y;
  };
  // ans 先存每个询问的 k，最后变成答案。
  // c[i] 先存位置 i 的最后一个槽是第几个（从 1 数），
  // f[i] 先存位置 i 当前生效的槽的下标（从 0 数）。
  // 用 32 位存，省内存也更快。
  vector<int> ans;
  vector<int32_t> c(a.size());
  for (auto [o, x, y, k] : ops)
    if (o != 'Q') ++c[x];
  for (int i = 1; i < ssize(a); ++i) c[i] += c[i - 1] + 1;
  int n = c.back();
  c.resize(n + 1);
  vector<int32_t> f(n + 1);
  vector<E> e;
  e.reserve(2 * n + ops.size() + 1 - a.size());
  e.resize(n);
  for (int i = 1; i < ssize(a); ++i)
  {
    f[i] = c[i - 1];
    e[f[i]] = {1, -1, a[i]};
  }
  for (auto [o, x, y, k] : ops)
  {
    if (o == 'Q') e.push_back({c[x - 1], int32_t(ans.size()), c[y]}), ans.push_back(k);
    else
    {
      // 赋值拆成两步：旧槽失效，新槽生效。
      e.push_back({f[x] + 1, -1, -1});
      ++f[x];
      e[f[x]] = {0, -1, y};
      e.push_back({f[x] + 1, -1, 1});
    }
  }

  vector<E> b(e.size());
  // e 的 [l, r) 里，前 cnt 个是槽，后面是按时间排的事件。
  // b 是同样大的草稿数组，每深入一层就和 e 交换角色。
  auto go = [&](auto&& self, int l, int r, int cnt, auto& e, auto& b) -> void
  {
    // 最后一个询问之后的修改没有用，删掉。没有询问就结束。
    while (l + cnt < r && e[r - 1].j < 0) --r;
    if (l + cnt == r) return;
    // 不同的值两两抵消，cand 是剩下的值，d 是剩下的个数。
    // total 是总和，用来算平均值。数值到 1e18 时，总和与下面的
    // cand*cnt 都会超过 long long，所以用 i128。
    int cand = 0, d = 0;
    i128 total = 0;
    for (int i = l; i < l + cnt; ++i)
    {
      int y = e[i].y;
      total += y;
      if (!d) cand = y;
      d += cand == y ? 1 : -1;
    }
    // 所有槽的值都一样，这个值就是答案。
    if (d == cnt)
    {
      for (int i = l + cnt; i < r; ++i)
        if (e[i].j >= 0) ans[e[i].j] = cand;
      return;
    }
    // 选分界 m，不超过 m 的去左边。cand 出现得多就紧贴它切：
    // 它比平均值大时 m 取 cand-1，否则取 cand。
    // 出现得不多就按平均值切。平均值为负时也要向下取整。
    int m;
    if (4 * d >= cnt) m = cand - (i128(cand) * cnt > total);
    else m = (total - (total < 0 ? cnt - 1 : 0)) / cnt;
    // 先分槽。左边的从 p 往后放，右边的从 q 往前放，最后再反转。
    // 从此 c[i] 改存前 i 个槽有几个去左边，f 改存左边的生效数。
    int p = l, q = r;
    for (int i = l; i < l + cnt; ++i)
    {
      bool left = e[i].y <= m;
      b[left ? p++ : --q] = e[i];
      c[i - l + 1] = p - l;
      if (left) f[p - l] = f[p - l - 1] + e[i].x;
    }
    // 左边没被改过时，f 是前缀和；第一次修改时才转成树状数组。
    bool changed = false;
    for (int i = l + cnt; i < r; ++i)
    {
      auto [x, j, y] = e[i];
      // 修改跟着它的槽走。第 x 个槽让 c 变大，说明它去了左边。
      bool left = j < 0 && c[x] > c[x - 1];
      if (j >= 0)
      {
        // z 是询问范围内，左边有几个生效的槽。
        // f 还是前缀和时读一格就够，变成树状数组后才逐段加。
        // 够 k 个就去左边；不够就从 k 里减掉 z，去右边。
        int z = 0;
        for (int k = c[y]; k; k = changed ? k & (k - 1) : 0) z += f[k];
        for (int k = c[x]; k; k = changed ? k & (k - 1) : 0) z -= f[k];
        left = ans[j] <= z;
        if (!left) ans[j] -= z;
        y = left ? c[y] : y - c[y];
      }
      else if (left)
      {
        // 前缀和相减，原地变成树状数组。
        if (!changed)
          for (int k = c[cnt]; k; --k) f[k] -= f[k & (k - 1)];
        changed = true;
        for (int k = c[x]; k <= c[cnt]; k += k & -k) f[k] += y;
      }
      // 把槽的编号换算成去的那一边里的新编号。
      b[left ? p++ : --q] = {left ? c[x] : x - c[x], j, y};
    }
    // 右边的槽和事件一起反转，恢复成先槽、后事件的原顺序。
    reverse(b.begin() + p, b.begin() + r);
    self(self, l, p, c[cnt], b, e);
    self(self, p, r, cnt - c[cnt], b, e);
  };
  go(go, 0, ssize(e), n, e, b);
  return ans;
}
} // namespace fast
#endif
