#ifndef ACM_GRAPH_SCC_IDS
#define ACM_GRAPH_SCC_IDS
// 求强连通分量（能互相走到的一组点），不用递归。
// next(u) 每次给出 u 的一个邻点，给完返回 0。
auto scc_ids(int n, auto next)
{
  // id 为 0：没访问。负数：能回到的最早的访问号。正数：分量号。
  // p 先存父亲，点走完后改存栈里的下一个点。
  // 用 32 位存，省内存也更快。
  vector<int32_t> p(n + 1), id(n + 1);
  // t 是下一个访问号，从 -n 递增，所以始终是负数。top 是栈顶。
  int t = -n, cnt = 0, top = 0;
  for (int s = 1; s <= n; ++s)
  {
    // u 是当前点，v 是它的下一个邻点。u 退回 0 就结束这一轮。
    for (int u = 0, v = s;; v = next(u))
    {
      if (!v)
      {
        // u 的邻点走完了，记为 v，准备退回它的父亲。
        v = u;
        u = abs(p[v]);
        // 父亲记成负数，说明 v 能回到更早的点，先进栈等着。
        if (p[v] < 0) p[v] = exchange(top, v);
        else
        {
          // v 是根。栈顶那些 id 不小于 id[v] 的点与它同组。
          ++cnt;
          while (top && id[top] >= id[v])
          {
            id[top] = cnt;
            top = p[top];
          }
          id[v] = cnt;
        }
      }
      if (!id[v])
      {
        // 第一次见到 v，走进去。
        p[v] = u;
        u = v;
        id[u] = t++;
      }
      else if (id[v] < id[u])
      {
        // v 能回到更早的点，u 也能。用负号记下，重复设置也不变。
        p[u] = -abs(p[u]);
        id[u] = id[v];
      }
      if (!u) break;
    }
  }
  return pair{cnt, vector<int>(id.begin(), id.end())};
}
#endif

#ifndef ACM_GRAPH_TWO_SAT
#define ACM_GRAPH_TWO_SAT
// 2-SAT：每条约束只涉及两个真假变量，求一组满足所有约束的取值。
// 写 i 表示变量 i 为真，写 -i 表示变量 i 为假。
struct TwoSat
{
  // n 只算原变量，后来新增的辅助变量不算。
  int n;
  // head[u] 是 u 最后加的边的编号，0 表示没有。
  // 每条边存成 {终点, 同一起点的前一条边}。
  // 用 32 位存，省内存也更快。
  vector<int32_t> head{0};
  vector<array<int32_t, 2>> edges{{}};

  TwoSat(int n) : n(n) { new_variable(n); }
  // 连续添加 k 个变量，返回第一个的编号。
  int new_variable(int k = 1)
  {
    int p = ssize(head) / 2;
    head.resize(2 * (p + k) + 1);
    return p + 1;
  }
  // 变量 i 占两个图上的点：为真是 2i，为假是 2i-1。
  static int id(int x) { return 2 * abs(x) - (x < 0); }
  // 只连 x 推出 y 这一条单向边。
  void arc(int x, int y)
  {
    int u = id(x);
    edges.push_back({(int32_t)id(y), head[u]});
    head[u] = ssize(edges) - 1;
  }
  // x 成立则 y 成立。反过来 y 不成立时 x 也不成立，所以连两条边。
  void imply(int x, int y)
  {
    arc(x, y);
    arc(-y, -x);
  }
  void add_or(int x, int y) { imply(-x, y); }
  // x 不成立会推出 x 成立，等于逼着 x 必须成立。
  void force(int x) { arc(-x, x); }

  // a 中至多一项成立。a 是普通列表，第一项就是有效数据。
  template <class A = vector<int>> void at_most_one(const A& a)
  {
    int m = a.size();
    // 项数少时两两互斥：一个成立，另一个就不成立。
    if (m <= 7)
    {
      for (int i = 0; i < m; ++i)
        for (int j = 0; j < i; ++j) imply(a[i], -a[j]);
      return;
    }
    // 项数多时排成 h 行 w 列，每行、每列各配一个辅助变量。
    int w = ceil(sqrt(m)), h = (m + w - 1) / w;
    int col = new_variable(w + h), row = col + w;
    // 某一项成立，它所在的列和行就成立。
    for (int i = 0; i < m; ++i)
    {
      imply(a[i], col + i % w);
      imply(a[i], row + i / w);
    }
    // 至多一列、至多一行成立，于是至多一个格子成立。
    at_most_one(views::iota(col, row));
    at_most_one(views::iota(row, row + h));
  }

  optional<vector<int>> solve() const
  {
    // c[u] 是点 u 所在强连通分量的编号，能互相到达的点编号相同。
    // p 是 head 的副本，遍历时只改它，所以 solve 可以反复调用。
    // mutable 表示允许改 p。没边时取到 0 号空边，v 是 0，表示给完了。
    auto [cnt, c] = scc_ids(ssize(head) - 1,
                            [&, p = head](int u) mutable
                            {
                              auto [v, i] = edges[p[u]];
                              p[u] = i;
                              return v;
                            });
    vector<int> a(n + 1);
    for (int i = 1; 2 * i < ssize(head); ++i)
    {
      // 真和假能互相推出，矛盾。辅助变量也要查。
      if (c[2 * i] == c[2 * i - 1]) return nullopt;
      // 编号小的分量在箭头方向的后面，选它不会再推出它的反面。
      if (i <= n) a[i] = c[2 * i] < c[2 * i - 1];
    }
    return a;
  }
};
#endif

#ifndef ACM_GRAPH_RANGE_SAT
#define ACM_GRAPH_RANGE_SAT
// 给 2-SAT 加区间约束：x 成立，则 a[l..r] 全部成立。
struct RangeSat
{
  // 只是引用外面的 sat，所以 sat 不能先销毁。
  TwoSat& sat;
  vector<int> a;
  // 线段树内部节点 i 对应辅助变量 base+i，为真表示整段都成立。
  int n, base;

  RangeSat(TwoSat& s, vector<int> v)
      : sat(s), a(move(v)), n(max<int>(0, ssize(a) - 1)),
        base(s.new_variable(max(0LL, n - 1)) - 1)
  {
    // 父亲成立，两个孩子就都成立。
    for (int i = 2; i < 2 * n; ++i) sat.imply(base + i / 2, id(i));
  }
  // 节点 i 对应的项。叶子是 n..2n-1，直接用 a 里的项。
  int id(int i) const { return i < n ? base + i : a[i - n + 1]; }
  void imply(int x, int l, int r)
  {
    // 从叶子往上，把区间拆成少数几个节点，x 只连这些节点。
    for (l += n - 1, r += n; l < r; l /= 2, r /= 2)
    {
      if (l & 1) sat.imply(x, id(l)), ++l;
      if (r & 1) --r, sat.imply(x, id(r));
    }
  }
};
#endif
