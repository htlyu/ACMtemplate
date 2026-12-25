#ifndef ACM_DATA_STRUCTURE_HISTORICAL_MAX_FAST
#define ACM_DATA_STRUCTURE_HISTORICAL_MAX_FAST
namespace fast
{
// 区间加、区间赋值，查当前最大值和历史最大值。
struct HistoricalMax
{
  // mx 是当前最大值，h 是历史最大值。
  // 本轮从标记上次清空时算起。peak 是本轮达到过的最大值，
  // post 是本轮第一次赋值之后达到过的最大值，-inf 表示没赋过值。
  struct Node
  {
    int mx, h, peak = -inf, post = -inf;
    // 当前最大值变成 now。top 是途中到过的最大值，
    // after 只算途中赋值之后的部分，没赋值就传 -inf。
    void put(int now, int top, int after)
    {
      // 本轮以前赋过值，那么 top 也发生在赋值之后，要并进 after。
      // 赋过值时 post 至少是 mx，没赋过时是 -inf，一比就知道。
      if (post >= mx) after = max(after, top);
      post = max(post, after);
      peak = max({peak, mx, top, after});
      h = max(h, peak);
      mx = now;
    }
  };
  int n;
  vector<Node> tr;
  // 把父亲 t 的标记传给孩子 a、b。
  static void push(Node& t, Node& a, Node& b)
  {
    if (t.peak == -inf) return;
    // 孩子还没更新，两者较大的就是父亲本轮开始时的最大值。
    int old = max(a.mx, b.mx);
    for (auto c : {&a, &b})
    {
      // d 是孩子与父亲最大值之差，小于等于 0。
      int d = c->mx - old;
      // 没赋过值就保持差距 d，赋过值则所有点都等于父亲的值。
      int now = t.post < t.mx ? t.mx + d : t.mx;
      c->put(now, t.peak + d, t.post);
    }
    t.peak = t.post = -inf;
  }
  // 所有操作共用：B 建树，= 赋值，+ 加，M 查当前最大，H 查历史最大。
  // op 在编译时就定了，用不到的分支会被去掉，不影响速度。
  template <char op> int walk(int l, int r, int v = 0, const int* a = nullptr)
  {
    int ans = -inf;
    // 节点 p 管 [L,R]，要处理的是 [l,r]。
    auto go = [&](auto self, int p, int L, int R) -> void
    {
      auto& t = tr[p];
      // 建树必须走到单个点，其他操作遇到整段就停。
      if (l <= L && R <= r && (op != 'B' || L == R))
      {
        if (op == 'B') t = {a[L], a[L]};
        else if (op == '=') t.put(v, -inf, v);
        else if (op == '+') t.put(t.mx + v, t.mx + v, -inf);
        else ans = max(ans, op == 'H' ? t.h : t.mx);
        return;
      }
      // 左孩子紧跟在 p 后面，左子树占 2*左边长度-1 个节点，
      // 再往后就是右孩子 q。这样总共只要 2n 的空间。
      int m = (L + R) / 2, q = p + 2 * (m - L + 1);
      auto &lc = tr[p + 1], &rc = tr[q];
      if (op != 'B') push(t, lc, rc);
      if (l <= m) self(self, p + 1, L, m);
      if (m < r) self(self, q, m + 1, R);
      // 修改后重算父亲，标记也一并清空。
      if (op != 'H' && op != 'M') t = {max(lc.mx, rc.mx), max(lc.h, rc.h)};
    };
    if (n > 0) go(go, 1, 1, n);
    return ans;
  }
  explicit HistoricalMax(const vector<int>& a) : n(ssize(a) - 1), tr(2 * a.size())
  {
    walk<'B'>(1, n, 0, a.data());
  }
  void add(int l, int r, int v) { walk<'+'>(l, r, v); }
  void assign(int l, int r, int v) { walk<'='>(l, r, v); }
  int maximum(int l, int r) { return walk<'M'>(l, r); }
  int historical_max(int l, int r) { return walk<'H'>(l, r); }
};
} // namespace fast
#endif
