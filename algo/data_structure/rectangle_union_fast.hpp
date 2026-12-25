#ifndef ACM_DATA_STRUCTURE_RECTANGLE_UNION_FAST
#define ACM_DATA_STRUCTURE_RECTANGLE_UNION_FAST
namespace fast
{
// 求若干个边平行于坐标轴的矩形一共盖住多大面积。
inline int rectangle_union_area(const vector<array<int, 4>>& rects)
{
  // e 是竖边 {横坐标, 纵坐标编号, 纵坐标编号}。
  // ys 先存 {纵坐标, 对应的竖边}，后来只用第一项存去重后的纵坐标。
  vector<array<int, 3>> e;
  vector<pair<int, int>> ys;
  e.reserve(2 * rects.size());
  ys.reserve(2 * rects.size());
  for (auto [x1, y1, x2, y2] : rects)
  {
    // 面积为 0 的矩形跳过。偶数号竖边是左边，奇数号是右边。
    if (x1 == x2 || y1 == y2) continue;
    ys.emplace_back(min(y1, y2), e.size());
    ys.emplace_back(max(y1, y2), e.size() + 1);
    e.push_back({min(x1, x2)});
    e.push_back({max(x1, x2)});
  }
  if (e.empty()) return 0;
  ranges::sort(ys, {}, &pair<int, int>::first);
  // 给纵坐标编号。左边存成先低后高，右边存成先高后低，
  // 之后看大小顺序就知道是进入还是离开矩形。
  // n 是最后一个编号。编号从 0 开始，所以它也是小段的个数。
  int n = -1;
  for (auto [y, i] : ys)
  {
    if (n < 0 || ys[n].first != y) ys[++n].first = y;
    e[i][1] = e[i ^ 1][2] = n;
  }
  ranges::sort(e, {}, [](auto& u) { return u[0]; });
  // n 个相邻纵坐标之间的小段是线段树的叶子，第 i 段是节点 n + i。
  // cnt 是直接记在节点上的整块覆盖次数，len 是块内被盖住的长度。
  struct Node
  {
    int cnt = 0, len = 0;
  };
  vector<Node> t(2 * n);
  // 没有被整块盖住时，长度由两个孩子相加，叶子则为 0。
  auto pull = [&](int p)
  {
    if (!t[p].cnt) t[p].len = p < n ? t[2 * p].len + t[2 * p + 1].len : 0;
  };
  int ans = 0, last = 0;
  for (auto [x, l, r] : e)
  {
    // 上一条竖边到这一条之间，被盖住的长度不变，加上这一条面积。
    ans += (x - last) * t[1].len;
    last = x;
    int d = l < r ? 1 : -1;
    if (d < 0) swap(l, r);
    l += n;
    r += n;
    // h 是当前这一层每个节点管几个叶子。
    int h = 1;
    // 给整块的次数加 d，再重算长度。p 管从 p*h-n 开始的 h 个叶子。
    auto tag = [&](int p)
    {
      t[p].cnt += d;
      if (t[p].cnt) t[p].len = ys[(p + 1) * h - n].first - ys[p * h - n].first;
      else pull(p);
    };
    // 从叶子往上，把左闭右开的 [l, r) 拆成若干整块。
    for (int a = l, b = r; a < b; a /= 2, b /= 2, h *= 2)
    {
      if (a & 1) tag(a), ++a;
      if (b & 1) --b, tag(b);
    }
    // 从左右两端的叶子往上，更新所有祖先的长度。
    // 右边那条路可能多一层，所以 a 会先变成 0。
    for (int a = l / 2, b = (r - 1) / 2; b; a /= 2, b /= 2)
    {
      if (a && a != b) pull(a);
      pull(b);
    }
  }
  return ans;
}
} // namespace fast
#endif
