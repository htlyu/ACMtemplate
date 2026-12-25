#ifndef ACM_DP_LOWER_HULL_FAST
#define ACM_DP_LOWER_HULL_FAST
namespace fast
{
// 不断加点 (x,y)，x 不减，查询 y-k*x 的最小值。
struct LowerHull
{
  struct Point
  {
    int x, y;
    int eval(int k) const { return y - k * x; }
  };
  // p 是还可能成为最优的点。h 与它对应，从 h[first] 开始。
  // h 的每一项是对应的点从哪个整数斜率起成为最优。
  // first 之前是单调查询已经丢掉的，攒多了再一起删。
  deque<Point> p;
  vector<int> h;
  int first = 0;
  // 把新点放到末尾，先弹掉被它完全盖过的旧点。
  void add(int x, int y)
  {
    int t = 0;
    while (!p.empty())
    {
      auto [u, v] = p.back();
      // 横坐标相同，只留 y 较小的点。
      if (x == u && y >= v) return;
      if (x > u)
      {
        // t 是 (y-v)/(x-u) 向上取整，从这个 k 起新点不比末尾点差。
        // 整数除法对负数本来就是向上取整，正数要先减 1 再加 1。
        t = y > v ? (y - v - 1) / (x - u) + 1 : (y - v) / (x - u);
        // 末尾的点还有一段斜率归它，保留。否则弹掉它再比。
        if (t > h.back()) break;
      }
      p.pop_back();
      h.pop_back();
    }
    // 第一个点从最小的斜率起就是最优。
    h.push_back(p.empty() ? -inf : t);
    p.push_back({x, y});
  }
  // 二分找最后一个起始斜率不超过 k 的点。
  int query(int k) const
  {
    auto a = h.begin() + first;
    return p[upper_bound(a, h.end(), k) - a - 1].eval(k);
  }
  // k 只增不减时用它。调用后，普通查询的 k 也不能比本次小。
  int query_increasing(int k)
  {
    while (first + 1 < ssize(h) && h[first + 1] <= k) ++first, p.pop_front();
    if (first * 2 >= ssize(h)) h.erase(h.begin(), h.begin() + first), first = 0;
    return p.front().eval(k);
  }
};
} // namespace fast
#endif
