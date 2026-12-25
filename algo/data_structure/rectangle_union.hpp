#ifndef ACM_DATA_STRUCTURE_RECTANGLE_UNION
#define ACM_DATA_STRUCTURE_RECTANGLE_UNION
// 扫描线：求若干个边平行于坐标轴的矩形一共盖住多大面积。
inline int rectangle_union_area(const vector<array<int, 4>>& rects)
{
  // ys 是所有纵坐标，排序去重后，用下标当编号。
  vector<int> ys;
  ys.reserve(2 * rects.size());
  for (auto [x1, y1, x2, y2] : rects)
  {
    ys.push_back(y1);
    ys.push_back(y2);
  }
  ranges::sort(ys);
  ys.erase(unique(ys.begin(), ys.end()), ys.end());
  auto id = [&](int y) { return ranges::lower_bound(ys, y) - ys.begin(); };

  // e 是竖边 {横坐标, d, l, r}，盖住编号 l 到 r 的小段。
  // 左边 d = 1，表示加进来。右边 d = -1，表示去掉。
  vector<array<int, 4>> e;
  e.reserve(2 * rects.size());
  for (auto [x1, y1, x2, y2] : rects)
  {
    // 面积为 0 的矩形跳过。
    if (x1 == x2 || y1 == y2) continue;
    int l = id(min(y1, y2)), r = id(max(y1, y2)) - 1;
    e.push_back({min(x1, x2), 1, l, r});
    e.push_back({max(x1, x2), -1, l, r});
  }
  if (e.empty()) return 0;
  ranges::sort(e);

  // 线段树的叶子是相邻两个纵坐标之间的小段，第 i 段从 ys[i] 到 ys[i+1]。
  // cnt 是直接记在这个节点上的整块覆盖次数，不下传给孩子。
  // len 是块内被盖住的长度。
  struct Node
  {
    int cnt = 0, len = 0;
  };
  int m = ssize(ys) - 1;
  vector<Node> tr(2 * bit_ceil((u64)m));
  // 换题改这里：节点 p 管第 L 到 R 段，怎么算被盖住的长度。
  auto pull = [&](int p, int L, int R)
  {
    if (tr[p].cnt) tr[p].len = ys[R + 1] - ys[L];
    else if (L == R) tr[p].len = 0;
    else tr[p].len = tr[2 * p].len + tr[2 * p + 1].len;
  };
  // 第 l 到 r 段的覆盖次数都加 d。
  auto update = [&](auto self, int p, int L, int R, int l, int r, int d) -> void
  {
    if (l <= L && R <= r) tr[p].cnt += d;
    else
    {
      int mid = (L + R) / 2;
      if (l <= mid) self(self, 2 * p, L, mid, l, r, d);
      if (mid < r) self(self, 2 * p + 1, mid + 1, R, l, r, d);
    }
    pull(p, L, R);
  };

  int ans = 0, last = e[0][0];
  for (auto [x, d, l, r] : e)
  {
    // 上一条竖边到这一条之间，被盖住的长度不变，加上这一条面积。
    ans += (x - last) * tr[1].len;
    last = x;
    update(update, 1, 0, m - 1, l, r, d);
  }
  return ans;
}
#endif
