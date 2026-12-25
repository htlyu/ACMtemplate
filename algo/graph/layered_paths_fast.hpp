#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
// 一条出边：终点、边权、原边编号（不需要就不填）。
struct WeightedArc
{
  int to, weight, id = 0;
};
// g[u] 存从 u 出发的所有边。
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_RADIX_HEAP
#define ACM_GRAPH_RADIX_HEAP
// 基数堆：弹出的距离不会变小时才能用。距离相同则后进先出。
struct RadixHeap
{
  // 0 号桶放距离等于 last 的点。其余 240 个桶对应十六进制的
  // 16 个位置，每个位置 15 种数字（1 到 15）。
  // 点号用 32 位存，省内存。
  vector<int32_t> b[241];
  // d[v] 是 v 当前的距离，in[v] 表示 v 还在堆里。
  vector<int>& d;
  vector<char> in;
  // last 是当前的最小距离，之后放进来的都不能比它小。
  int last = 0;

  explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {}
  void push(int v, int x)
  {
    in[v] = 1;
    d[v] = x;
    // 把 x 和 last 写成十六进制，j 是最高的不同位（个位为 0），
    // digit 是 x 在这一位的数字。x 更大，所以 digit 不会是 0。
    int j = (bit_width((u64)(last ^ x)) - 1) / 4;
    int digit = x >> (4 * j) & 15;
    b[x == last ? 0 : 15 * j + digit].push_back(v);
  }
  int pop()
  {
    for (int i = 1;;)
    {
      // 0 号桶里都是最近的点，从末尾取。in 为 0 的是旧记录。
      while (!b[0].empty())
      {
        int v = b[0].back();
        b[0].pop_back();
        if (!in[v]) continue;
        in[v] = 0;
        return v;
      }
      // 0 号桶空了，找下一个非空桶。全空就复位，返回 0。
      while (i < 241 && b[i].empty()) ++i;
      if (i == 241) return last = 0;
      // 倒着扫，每个点只留最后放入的一份，旧的改成 0。同时求最小值。
      last = inf;
      for (auto& v : b[i] | views::reverse)
      {
        if (in[v]) last = min(last, d[v]);
        else v = 0;
        // v 刚改成 0 时，这句只是清 in[0]，没有影响。
        in[v] = 0;
      }
      // last 变了，按原来的先后重新分桶，都会落到编号更小的桶。
      for (int v : b[i])
        if (v) push(v, d[v]);
      b[i].clear();
      // 桶占的内存太大就还回去。
      if (b[i].capacity() > d.size() / 241) b[i] = vector<int32_t>();
    }
  }
};
#endif

#ifndef ACM_GRAPH_LAYERED_PATHS_FAST
#define ACM_GRAPH_LAYERED_PATHS_FAST
namespace fast
{
// 最多 k 条边免费，求 s 到每个点的最小费用。
vector<int> free_edge_paths(const WeightedGraph& g, int s, int k)
{
  vector<int> d(g.size(), inf);
  if (g.size() <= 1) return d;
  // 不绕圈的路最多有点数减 1 条边，k 条免费，付费的最多 limit 条。
  int limit = max(0LL, ssize(g) - 2 - k);
  // paid[v] 是到 v 已付费的边数，order 从近到远记本层变便宜的点。
  vector<int> paid(g.size()), order;
  // 堆直接读写 d，push 时会顺手写好距离。
  RadixHeap q(d);
  q.push(s, 0);
  for (;;)
  {
    // 在同一层内跑 Dijkstra，只走付费边。
    while (int u = q.pop())
    {
      order.push_back(u);
      // 付费边数到上限就不再付费，剩下的路留给免费边。
      if (paid[u] < limit)
        for (auto [v, w, id] : g[u])
          if (d[u] + w < d[v]) q.push(v, d[u] + w), paid[v] = paid[u] + 1;
    }
    // 免费次数用完，或者这一层没有点变便宜，结束。
    if (k == 0 || order.empty()) return d;
    --k;
    // 再用一条免费边，进入下一层。从远到近处理：
    // v 比 u 远，若也在 order 里就已处理完，此时改 d[v] 不会连用两次。
    for (int u : views::reverse(order))
      for (auto [v, w, id] : g[u])
        if (d[u] < d[v]) q.push(v, d[u]), paid[v] = paid[u];
    order.clear();
  }
}
} // namespace fast
#endif
