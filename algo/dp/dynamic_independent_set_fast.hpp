#ifndef ACM_DP_DYNAMIC_INDEPENDENT_SET_FAST
#define ACM_DP_DYNAMIC_INDEPENDENT_SET_FAST
namespace fast
{
// 树上最大权独立集，可以随时改一个点的权值。
struct DynamicIndependentSet
{
  // 一段链的四个答案。a、b 允许选链首，c、d 禁止选链首。
  // a、c 禁止选链尾，b、d 允许选链尾。
  // 默认值是空链，c 是 -inf，拼接时就不会选中被禁的端点。
  struct Mat
  {
    int a = 0, b = 0, c = -inf, d = 0;
    // 允许选链首比禁止选链首多得多少。
    int gain() const { return b - d; }
    bool operator==(const Mat&) const = default;
  };
  // l、r 是平衡树的左右孩子，p 是父亲。
  // 平衡树的根没有父亲，p 改存负数，指向上面那条链的点。
  // 最上面那条链的根存 0。
  // w 是点权（负数当 0），x 是 w 减去所有轻儿子的增益。
  // 轻儿子是和父亲不在同一条链上的孩子。
  // f 是平衡树这棵子树对应的一段链的答案。
  // 编号用 32 位存，省内存也更快。
  struct Node
  {
    int32_t l = 0, r = 0, p = 0;
    int w = 0, x = 0;
    Mat f;
  };
  vector<Node> t;
  // ans 是整棵树的答案。
  int ans = 0;
  // 按左段、u、右段的顺序拼起来。
  void pull(int u)
  {
    auto& z = t[u];
    auto [a, b, c, d] = t[z.l].f;
    auto [e, f, g, h] = t[z.r].f;
    // p、q 是左段加上 u 的最优值，分别允许、禁止选链首。
    int x = max(0LL, z.x), p = max(b, a + x), q = max(d, c + x);
    // 两种情况：不选 u，右段随意；或不选右段的头，u 随意。
    z.f = {max(b + e, p + g), max(b + f, p + h), max(d + e, q + g), max(d + f, q + h)};
  }
  DynamicIndependentSet(const vector<vector<int>>& g, const vector<int>& w) : t(g.size())
  {
    if (g.size() <= 1) return;
    // 从 1 号点 BFS，q 里父亲总排在孩子前面。
    vector<int32_t> q(g.size());
    int end = 1;
    q[0] = 1;
    for (int i = 0; i < end; i++)
    {
      int u = q[i];
      t[u].w = t[u].x = max(0LL, w[u]);
      for (int v : g[u])
        if (v != t[u].p) t[v].p = u, q[end++] = v;
    }
    // 建链前 l 暂存最大的孩子，r 暂存子树大小。
    // 把 q 的 l 到 r-1 这段链建成平衡树。
    // 切点让两边的点数（连同轻子树）接近。
    auto build = [&](auto&& self, int l, int r, int p) -> int
    {
      if (l == r) return 0;
      int h = (t[q[l]].r + t[q[r]].r) / 2;
      int m = partition_point(q.begin() + l + 1, q.begin() + r,
                              [&](int v) { return t[v].r > h; }) -
              q.begin() - 1;
      int u = q[m];
      auto& z = t[u];
      z.p = p;
      z.l = self(self, l, m, u);
      z.r = self(self, m + 1, r, u);
      pull(u);
      return u;
    };
    // 倒着处理，孩子先于父亲。每个孩子和当前最大的孩子比，
    // 输的那个成为新链的链首，为它建链。1 号点最后建链。
    while (end)
    {
      auto u = q[--end];
      int p = t[u].p;
      ++t[u].r;
      if (p)
      {
        t[p].r += t[u].r;
        if (t[u].r > t[t[p].l].r) swap(u, t[p].l);
      }
      if (!u) continue;
      // q 的后半段已经用完，借来放这条链。末尾放 0 作边界。
      int j = end;
      for (; u; u = t[u].l) q[j++] = u;
      q[j] = 0;
      auto f = t[build(build, end, j, -p)].f;
      // 整条链先按链首可选计入答案，再从父亲的权值里扣掉增益。
      ans += f.b;
      t[p].x -= f.gain();
    }
  }
  // 改权值后一路往上重算，某一步结果没变就可以停。
  void set(int u, int w)
  {
    w = max(0LL, w);
    t[u].x += w - exchange(t[u].w, w);
    while (u)
    {
      auto& z = t[u];
      auto old = z.f;
      pull(u);
      if (old == z.f) break;
      // 到了这条链的平衡树的根，把增益变化传给上面那条链。
      if (z.p <= 0)
      {
        ans += z.f.b - old.b;
        if (old.gain() == z.f.gain()) break;
        t[-z.p].x += old.gain() - z.f.gain();
      }
      u = abs(z.p);
    }
  }
  int best() const { return ans; }
};
} // namespace fast
#endif
