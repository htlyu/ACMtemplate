#ifndef ACM_MISC_SUBSET_COUNT_FAST
#define ACM_MISC_SUBSET_COUNT_FAST
namespace fast
{
// 数出 a[1..n] 有多少个子集，元素和不超过 limit。含空集。
inline int count_subsets_leq(const vector<int>& a, int limit)
{
  int n = max<int>(0, ssize(a) - 1);
  // 把负数改看成“不选它就加上绝对值”，全部变成非负数。
  // 合格就是新的和小于 lo。不合格的选法把选与不选对调，
  // 对调后的和小于 hi。两种里数一种就行。
  int lo = limit + 1, hi = -limit;
  vector<int> v;
  for (int i = 1; i <= n; ++i)
  {
    if (a[i] < 0) lo -= a[i];
    else hi += a[i];
    if (a[i]) v.push_back(abs(a[i]));
  }
  // 选较小的界 t，表会更小。0 不进 v，最后再乘回来。
  int t = min(lo, hi);
  ranges::sort(v);
  int m = v.size();
  // 最大的四个数单独枚举选或不选，h 存各种选法剩下的界。
  vector<int> h{t};
  for (int i = 0; i < 4 && !v.empty(); ++i)
  {
    for (int j = h.size() - 1; j >= 0; --j) h.push_back(h[j] - v.back());
    v.pop_back();
  }
  // 一格存两样东西：高位是子集和，低 59 位是方案数。
  // 和相同的方案不超过 C(62,31)，小于 2 的 59 次方，装得下。
  // 两样合起来超过 64 位，long long 放不下，所以用 i128。
  constexpr int mask = (1LL << 59) - 1;
  vector<i128> b{1}, c{1};
  i128 cap = (i128)t << 59;
  int prev = 0;
  for (int x : v)
  {
    if (x >= t) break;
    // b、c 是两半的表，按和升序。相同的数归同一半，新数给短的。
    if (x != prev && b.size() > c.size()) swap(b, c);
    prev = x;
    i128 add = (i128)x << 59;
    // 选上 x 后和仍小于 t 的有 j 项，从后往前合并，不必另开数组。
    // b 的前 i 项是还没放的旧项，结果从第 k 项往前填。
    int i = b.size(), j = ranges::lower_bound(b, cap - add) - b.begin(), k = i + j;
    b.resize(k);
    while (j)
    {
      i128 y = b[--j] + add;
      // 先放和更大的旧项。遇到和相同的，把方案数加到一起。
      while (b[i - 1] > (y | mask)) b[--k] = b[--i];
      if ((b[i - 1] ^ y) <= mask) y += b[--i] & mask;
      b[--k] = y;
    }
    // 合并掉的重复项留下空格，删去。
    b.erase(b.begin() + i, b.begin() + k);
  }
  int ans = 0;
  // b 从大到小，c 的指针只往右走，sum 是能配对的方案数。
  for (int r : h)
  {
    int j = 0, sum = 0;
    cap = (i128)r << 59;
    for (auto x : b | views::reverse)
    {
      while (j < ssize(c) && c[j] < cap - x) sum += c[j++] & mask;
      ans += sum * (x & mask);
    }
  }
  // 每个 0 选不选都行，各乘 2。若数的是不合格的，用总数减。
  ans *= 1LL << (n - m);
  return lo <= hi ? ans : (1LL << n) - ans;
}
} // namespace fast
#endif
