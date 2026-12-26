#ifndef ACM_DATA_STRUCTURE_HISTORICAL_MAX
#define ACM_DATA_STRUCTURE_HISTORICAL_MAX
// 区间加、区间赋值，查当前最大值和历史最大值。
struct HistoricalMax
{
  // mx 是当前最大值，h 是历史最大值。后四个是还没传给孩子的标记：
  // 先加 add，加的途中累计最多加到过 hadd。
  // 再赋值成 cov，赋值后最高到过 hcov。cov 为 -inf 表示没赋过值。
  struct Node
  {
    int mx = -inf, h = -inf, add = 0, hadd = 0, cov = -inf, hcov = -inf;
  };
  int n;
  // 节点 p 的孩子是 2p 和 2p + 1，根是 1。
  vector<Node> tr;

  // 整段加 v，途中累计最多加到过 hv。
  void apply_add(int p, int v, int hv)
  {
    auto& t = tr[p];
    // 历史值要用旧的 mx 算，所以先改 h，再改 mx。
    t.h = max(t.h, t.mx + hv);
    t.mx += v;
    if (t.cov != -inf)
    {
      // 已经赋过值，再加 v 等于把赋的值改大 v。
      t.hcov = max(t.hcov, t.cov + hv);
      t.cov += v;
    }
    else
    {
      t.hadd = max(t.hadd, t.add + hv);
      t.add += v;
    }
  }
  // 整段变成 v，赋值后最高到过 hv。
  void apply_cov(int p, int v, int hv)
  {
    auto& t = tr[p];
    t.h = max(t.h, hv);
    t.hcov = max(t.hcov, hv);
    t.mx = t.cov = v;
  }
  void pull(int p)
  {
    tr[p].mx = max(tr[2 * p].mx, tr[2 * p + 1].mx);
    tr[p].h = max(tr[2 * p].h, tr[2 * p + 1].h);
  }
  // 往孩子走之前先下传标记。加法发生在赋值之前，所以先传加法。
  void push(int p)
  {
    auto& t = tr[p];
    for (int c : {2 * p, 2 * p + 1})
    {
      if (t.add || t.hadd) apply_add(c, t.add, t.hadd);
      if (t.cov != -inf) apply_cov(c, t.cov, t.hcov);
    }
    t.add = t.hadd = 0;
    t.cov = t.hcov = -inf;
  }

  // 下面的递归函数里，节点 p 管 [L,R]，要处理的是 [l,r]。
  void build(int p, int L, int R, const vector<int>& a)
  {
    if (L == R)
    {
      tr[p].mx = tr[p].h = a[L];
      return;
    }
    int m = (L + R) / 2;
    build(2 * p, L, m, a);
    build(2 * p + 1, m + 1, R, a);
    pull(p);
  }
  // cover 为真是赋值成 v，为假是加 v。
  void update(int p, int L, int R, int l, int r, int v, bool cover)
  {
    if (l <= L && R <= r)
    {
      // 换题改这里：整段被一次操作盖住时怎么变。
      // 只加这一次，途中最多加到 max(v, 0)，0 是还没加的时候。
      if (cover) apply_cov(p, v, v);
      else apply_add(p, v, max(v, 0LL));
      return;
    }
    push(p);
    int m = (L + R) / 2;
    if (l <= m) update(2 * p, L, m, l, r, v, cover);
    if (m < r) update(2 * p + 1, m + 1, R, l, r, v, cover);
    pull(p);
  }
  // 返回 {当前最大值, 历史最大值}。
  pair<int, int> query(int p, int L, int R, int l, int r)
  {
    if (l <= L && R <= r) return {tr[p].mx, tr[p].h};
    push(p);
    int m = (L + R) / 2;
    if (r <= m) return query(2 * p, L, m, l, r);
    if (m < l) return query(2 * p + 1, m + 1, R, l, r);
    auto [a, b] = query(2 * p, L, m, l, r);
    auto [c, d] = query(2 * p + 1, m + 1, R, l, r);
    return {max(a, c), max(b, d)};
  }

  // 下面是平时调用的函数，下标从 1 开始，a[0] 不用。
  explicit HistoricalMax(const vector<int>& a)
      : n(ssize(a) - 1), tr(2 * bit_ceil(u64(max(n, 0LL))))
  {
    if (n > 0) build(1, 1, n, a);
  }
  void add(int l, int r, int v) { update(1, 1, n, l, r, v, false); }
  void assign(int l, int r, int v) { update(1, 1, n, l, r, v, true); }
  int maximum(int l, int r) { return query(1, 1, n, l, r).first; }
  int historical_max(int l, int r) { return query(1, 1, n, l, r).second; }
};
#endif
