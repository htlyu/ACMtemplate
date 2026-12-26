#ifndef ACM_DATA_STRUCTURE_HISTORICAL_SUM
#define ACM_DATA_STRUCTURE_HISTORICAL_SUM
// 历史和：区间加、区间采样，查一段的当前和与历史和。
// 采样 t 次，就是给每个位置的历史值加上 t 份当前值。
struct HistoricalSum
{
  // sum 是当前和，his 是历史和，后三个是还没传给孩子的懒标记：
  // 孩子里的每个数，历史值先加 times 份旧的当前值，再加 hadd，
  // 最后当前值加 add。
  struct Node
  {
    // 只用加减乘，按 2^64 取低位。查询答案需要能用有符号整数表示。
    u64 sum, his, add, times, hadd;
  };
  int n;
  vector<Node> tr;
  explicit HistoricalSum(int n) : n(n), tr(2 * bit_ceil((u64)n)) {}
  // 换题改这里：长 len 的整段收到标记 (a, t, h) 后怎么变。
  // 三个数依次对应 add、times、hadd。
  // 历史值要用旧的当前值算，所以先改 his、hadd，再改 sum、add。
  void apply(int p, int len, u64 a, u64 t, u64 h)
  {
    auto& x = tr[p];
    x.his += x.sum * t + h * len;
    x.sum += a * len;
    // 新标记的 t 次采样，会把已经攒下的 add 也各加一遍。
    x.hadd += x.add * t + h;
    x.times += t;
    x.add += a;
  }
  void pull(int p)
  {
    tr[p].sum = tr[2 * p].sum + tr[2 * p + 1].sum;
    tr[p].his = tr[2 * p].his + tr[2 * p + 1].his;
  }
  // 把 p 的标记传给左右孩子，长度分别是 ln 和 rn。
  void push(int p, int ln, int rn)
  {
    auto& x = tr[p];
    if (!x.add && !x.times && !x.hadd) return;
    apply(2 * p, ln, x.add, x.times, x.hadd);
    apply(2 * p + 1, rn, x.add, x.times, x.hadd);
    x.add = x.times = x.hadd = 0;
  }
  // 节点 p 管第 L 到 R 项，给其中的第 l 到 r 项打标记 (a, t, 0)。
  // 区间加时 t = 0，采样时 a = 0，所以两种操作共用这个函数。
  void update(int p, int L, int R, int l, int r, int a, int t)
  {
    if (l <= L && R <= r)
    {
      apply(p, R - L + 1, a, t, 0);
      return;
    }
    int m = (L + R) / 2;
    push(p, m - L + 1, R - m);
    if (l <= m) update(2 * p, L, m, l, r, a, t);
    if (m < r) update(2 * p + 1, m + 1, R, l, r, a, t);
    pull(p);
  }
  pair<u64, u64> query(int p, int L, int R, int l, int r)
  {
    if (l <= L && R <= r) return {tr[p].sum, tr[p].his};
    int m = (L + R) / 2;
    u64 sum = 0, his = 0;
    push(p, m - L + 1, R - m);
    if (l <= m) tie(sum, his) = query(2 * p, L, m, l, r);
    if (m < r)
    {
      auto [s, h] = query(2 * p + 1, m + 1, R, l, r);
      sum += s;
      his += h;
    }
    return {sum, his};
  }
  void add(int l, int r, int v) { update(1, 1, n, l, r, v, 0); }
  void sample(int l, int r, int times = 1) { update(1, 1, n, l, r, 0, times); }
  // first 是当前和，second 是历史和。
  pair<int, int> query(int l, int r) { return query(1, 1, n, l, r); }
};
#endif
