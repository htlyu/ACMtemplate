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

#ifndef ACM_TREE_CENTROID_PAIRS_FAST
#define ACM_TREE_CENTROID_PAIRS_FAST
namespace fast
{
// 点分治：数树上有多少对点，路径权值和不超过 limit。
inline int centroid_pairs(const WeightedGraph& g, int limit)
{
  int n = ssize(g) - 1, ans = 0;
  if (n < 2) return 0;
  // a 的每项把两个数压在一起：高位是到重心的距离，低 32 位是编号。
  // 编号先存点号，后面换成分支号（从重心的哪个邻居进来）。
  // 距离可到 1e15，要 50 位，再加 32 位编号超过 64 位，所以用 i128。
  constexpr i128 B = 1LL << 32;
  // p[u] 是本轮的父亲，p[u] 等于 u 表示已删除。sz[u] 是子树大小。
  // 用 32 位存，省内存也更快。
  vector<uint32_t> p(n + 1), sz(n + 1);
  // todo 存每个待处理连通块的重心。第一块任选点 1。
  vector<int> todo{1};
  vector<i128> a, b;
  while (!todo.empty())
  {
    int c = todo.back();
    todo.pop_back();
    // 删掉 c，剩下的各块互不相连。
    p[c] = c;
    // 本轮的最小、最大距离，都乘了 B。
    i128 lo = 0, hi = 0;
    // 来自不同分支的点对总数。
    int pairs = 0;
    // c 自己也算一个点，距离是 0。
    a.assign(1, c);
    for (auto [v, w, id] : g[c])
      if (p[v] != v)
      {
        // v 是一个分支的根，l 是在它之前已收集的点数。
        int l = a.size();
        p[v] = c;
        a.push_back(w * B + v);
        // a 同时当队列，从 v 往外扩，算每个点到 c 的距离。
        for (int i = l; i < ssize(a); ++i)
        {
          int u = (uint32_t)a[i];
          i128 d = a[i] - u;
          lo = min(lo, d);
          hi = max(hi, d);
          sz[u] = 1;
          for (auto [to, len, k] : g[u])
            if (p[to] != to && to != p[u])
            {
              p[to] = u;
              a.push_back(d + len * B + to);
            }
        }
        // 倒着走就是先孩子后父亲。累加子树大小，点号换成分支号 v。
        int m = ssize(a) - l, next = 0;
        for (int i = ssize(a) - 1; i > l; --i)
        {
          int u = (uint32_t)a[i];
          a[i] += v - u;
          // 第一个子树占到一半的点，就是这个分支的重心。
          if (!next && 2LL * sz[u] >= m) next = u;
          sz[p[u]] += sz[u];
        }
        // 分支里的 m 个点，每个都能和前面 l 个点配对。
        pairs += l * m;
        if (m > 1) todo.push_back(next ? next : v);
      }
    sz[c] = 1;
    // 最小距离的两倍都超标，一对也没有。
    if ((lo >> 32) * 2 > limit) continue;
    // 最大距离的两倍也不超标，全部算上。
    if ((hi >> 32) * 2 <= limit)
    {
      ans += pairs;
      continue;
    }
    // 按距离排序。点多时用基数排序：从低位到高位，
    // 每次只按 10 个二进制位分堆，再按堆的顺序放回。
    if (a.size() < 512) ranges::sort(a);
    else
    {
      b.resize(a.size());
      for (int k = 32; (hi - lo) >> k; k += 10)
      {
        int count[1024]{};
        // 减去 lo，负距离也变成非负数。
        auto digit = [&](i128 x) { return ((x - lo) >> k) & 1023; };
        for (i128 x : a) ++count[digit(x)];
        partial_sum(count, count + 1024, count);
        for (i128 x : views::reverse(a)) b[--count[digit(x)]] = x;
        a.swap(b);
      }
    }
    // 双指针数点对。sz[v] 现在是分支 v 在 l 到 r 之间剩下的点数。
    // l 的距离最小，它加 r 还超标，r 就配不成任何点，丢掉。
    for (int l = 0, r = ssize(a) - 1; l < r;)
    {
      if ((a[l] >> 32) + (a[r] >> 32) > limit)
      {
        --sz[(uint32_t)a[r]];
        --r;
      }
      else
      {
        // same 是 l 到 r 之间和 l 同一分支的点数，含 l 自己。
        // l 和右边每个点都能配，再扣掉同一分支的。
        auto& same = sz[(uint32_t)a[l]];
        ans += r - l + 1 - same;
        --same;
        ++l;
      }
    }
  }
  return ans;
}
} // namespace fast
#endif
