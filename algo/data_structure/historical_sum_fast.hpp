#ifndef ACM_DATA_STRUCTURE_HISTORICAL_SUM_FAST
#define ACM_DATA_STRUCTURE_HISTORICAL_SUM_FAST
namespace fast
{
// 历史和：区间加、区间采样，查一段的当前和与历史和。
// 采样 times 次，就是给每个位置的历史值加上 times 份当前值。
struct HistoricalSum
{
  // sum 是当前和，his 是历史和。除以 3 的技巧要靠 u64 自然溢出，
  // 所以中间量都用 u64，返回时再变回 int。
  struct Data
  {
    u64 sum, his;
  };
  struct Node
  {
    // 节点把一段等分三份，这里存后两份的偏差，即比三份的平均多多少。
    // 三个偏差相加为 0，第一份的偏差可以算出来，不用存。
    Data diff[2];
    // 整段一起采样的次数，只记在这里，不往下传。
    u64 times;
  };
  // total 是整棵树的合计，pad 是其中虚点的合计。
  Data total{}, pad{};
  // m 是补齐后的长度，为 3 的幂。第 n 点之后补出来的点叫虚点。
  int n, m = 1;
  vector<Node> tr;
  explicit HistoricalSum(int n) : n(n), tr(n / 2 + bit_width(u64(n)))
  {
    while (m < n) m *= 3;
  }
  // 三种操作共用：加号是区间加，S 是采样，问号是查询。
  // v 是加数或采样次数。op 在编译时就定了，用不到的分支会被去掉。
  template <char op> pair<int, int> walk(int l, int r, u64 v = 0)
  {
    // 虚点始终照抄第 n 点，所以碰到第 n 点就一直改到 m。
    if (r == n)
    {
      r = m;
      if (op == '+') pad.sum += v * (m - n);
      if (op == 'S') pad.his += v * pad.sum;
    }
    // visit 处理从 x 开始的 k 个点：在范围外或整段都在范围内时
    // 直接得出结果，否则调用下面的 split 拆成三份。
    // now 是这 k 个点的两种和，t 是祖先的采样次数。
    // 查询返回取到的和，修改返回两种和各增加多少。
    auto visit = [&](auto& split, int p, int x, int k, Data now, u64 t) -> Data
    {
      if (x > r || x + k <= l) return {};
      if (l <= x && x + k - 1 <= r)
      {
        // 祖先的采样稍后会按新值补记，先扣掉其中多算的部分。
        if (op == '+') return {v * k, -v * k * t};
        if (op == 'S')
        {
          // 单个点没有节点，全是虚点的段也没分配节点，都不用记。
          if (k > 1 && x <= n) tr[p].times += v;
          return {0, v * now.sum};
        }
        return now;
      }
      // 只传这种操作用得到的量，其余传 0。
      return split(split, p, x, k, {op == '+' ? 0 : now.sum, op == '?' ? now.his : 0},
                   op == '+' ? t : 0);
    };
    // 拆开节点 p，分别处理它的三份，再合并结果。
    auto split = [&](auto& self, int p, int x, int k, Data now, u64 t) -> Data
    {
      auto& [diff, times] = tr[p];
      // u64 溢出后 3 * inv 恰好等于 1，所以乘 inv 就是除以 3。
      // 除不尽也没关系，之后乘回 3 仍得到原来的数。
      constexpr u64 inv = u64(-1) / 3 * 2 + 1;
      // 历史和先扣掉本节点的采样，最后再补。除以 3 得到平均。
      now.his = (now.his - now.sum * times) * inv;
      now.sum *= inv;

      k /= 3;
      t += times;
      // 一份的和等于平均加上它的偏差 b。
      auto part = [&](Data b)
      { return visit(self, p + 1, x, k, {now.sum + b.sum, now.his + b.his}, t); };
      // 第一份的偏差是后两份偏差之和的相反数。
      auto& [b, c] = diff;
      Data ans = part({-b.sum - c.sum, -b.his - c.his});
      // 父亲先编号，再依次编三份。每份有 k / 2 个节点，跳过它们。
      for (auto& d : diff)
      {
        x += k;
        p += k / 2;
        Data res = part(d);
        if (op != '?') d.sum += res.sum, d.his += res.his;
        ans.sum += res.sum;
        ans.his += res.his;
      }
      // 总和变了，平均也跟着变，偏差要减去平均的增量。
      if (op != '?')
        for (auto& d : diff) d.sum -= ans.sum * inv, d.his -= ans.his * inv;
      // 补上本节点整段采样 times 次带来的历史和。
      ans.his += times * ans.sum;
      return ans;
    };
    auto [sum, his] = visit(split, 0, 1, m, total, 0);
    if (op != '?') total.sum += sum, total.his += his;
    // 查到末尾时，扣掉多算的虚点。
    if (op == '?' && r == m) sum -= pad.sum, his -= pad.his;
    return {sum, his};
  }
  void add(int l, int r, int v) { walk<'+'>(l, r, v); }
  void sample(int l, int r, int times = 1) { walk<'S'>(l, r, times); }
  pair<int, int> query(int l, int r) { return walk<'?'>(l, r); }
};
} // namespace fast
#endif
