#ifndef ACM_DATA_STRUCTURE_SEGMENT_BEATS_FAST
#define ACM_DATA_STRUCTURE_SEGMENT_BEATS_FAST
namespace fast
{
// 吉司机线段树：区间加、取小、取大，并记历史最大值和被压低次数。
struct SegmentBeats
{
  // 一个点：x 是当前值，h 是历史最大值，c 是被压低的次数。
  // h 初始为 -inf，此时 x > h，表示这个位置还没放数。
  // 也用来表示一次变化：变成 x，途中最高到 h，被压低 c 次。
  struct Point
  {
    int x = 0, h = -inf, c = 0;
  };
  // 一个区间。点按当前值分三组：最大值组、最小值组、其余的中间组。
  struct Node
  {
    int sum = 0;
    int mx = -inf, mn = inf, history = -inf;
    // count 是有数的位置数，另两个是等于最大值、最小值的个数。
    // 默认都等于 count，所以 {x, x, x, h, 1} 就是只有一个点的区间。
    int count = 0, high_count = count, low_count = count;
    // 严格小于最大值的最大数，严格大于最小值的最小数。
    int second_max = -inf, second_min = inf;
    // 本轮指上次下传或合并之后。old_second 是本轮开始时的次大值。
    // caps 是最大值组本轮被压低的次数。
    int old_second = 0, caps = 0;
    // 三组本轮达到过的最大值，中间组记的是次大值那个点的。
    // high_peak 为 -inf 表示没有要下传的东西。
    int high_peak = -inf, low_peak = -inf, mid_peak = -inf;
    // 把标记当函数用：本轮开始时值为 x 的点，现在变成了什么。
    Point operator()(int x) const
    {
      // 原来比次大值还大，就是最大值组的。
      if (mx == mn || x > old_second) return {mx, high_peak, caps};
      // d 是 x 原来比次大值小多少。中间组整体平移，d 不变。
      // 最小值组可能被抬高，离次大值只会更近，所以用大于等于判断。
      int d = old_second - x;
      if (d >= second_max - mn) return {mn, low_peak, 0};
      return {second_max - d, mid_peak - d, 0};
    }
  };
  // 长度不超过 B 的区间不再往下分，点直接存在 leaf 里。
  static constexpr int B = 16;
  int n;
  vector<Node> tr;
  vector<Point> leaf;
  // 用 a、b 两段算出 t。t 可以就是 a，所以最大、最小值要最后写。
  static void merge(Node& t, const Node& a, const Node& b)
  {
    t.history = max(a.history, b.history);
    t.sum = a.sum + b.sum;
    t.count = a.count + b.count;
    int hi = max(a.mx, b.mx);
    int lo = min(a.mn, b.mn);

    // 两边最大值相同就把个数相加，最小值同理。
    t.high_count = (a.mx >= b.mx ? a.high_count : 0) + (b.mx >= a.mx ? b.high_count : 0);
    t.low_count = (a.mn <= b.mn ? a.low_count : 0) + (b.mn <= a.mn ? b.low_count : 0);
    // 某一边的最大值若不是总最大值，它也能当次大值的候选。
    t.second_max =
        max(a.mx == hi ? a.second_max : a.mx, b.mx == hi ? b.second_max : b.mx);
    t.second_min =
        min(a.mn == lo ? a.second_min : a.mn, b.mn == lo ? b.second_min : b.mn);

    t.old_second = t.second_max;
    t.mx = hi;
    t.mn = lo;
  }
  // 给整段打标记。f 说明一个值会变成什么，可以是操作或父亲的标记。
  static void apply(Node& t, const auto& f)
  {
    if (!t.count) return;

    // 一组有 k 个点，值都是 x。改成新值，同时更新总和与本轮最高值
    // peak，返回这组被压低几次。
    auto change_group = [&](int& x, int& peak, int k)
    {
      auto [y, h, c] = f(x);
      peak = max(peak, h);
      t.sum += (y - x) * k;
      x = y;
      return c;
    };
    t.caps += change_group(t.mx, t.high_peak, t.high_count);
    t.history = max(t.history, t.high_peak);
    // 整段只有一种数，改完最大值就全改完了。
    if (t.high_count == t.count) t.mn = t.mx;
    else
    {
      change_group(t.mn, t.low_peak, t.low_count);
      // 只有两种数时，中间组是 0 个点，但次大值也要跟着变。
      change_group(t.second_max, t.mid_peak, t.count - t.high_count - t.low_count);
      t.second_min = f(t.second_min).x;
    }
  }
  // 所有操作共用：= 赋值，+ 加，< 取小，> 取大，? 查询。
  // op 在编译时就定了，用不到的分支会被去掉，不影响速度。
  template <char op> Node walk(int l, int r, int v = 0, const int* a = nullptr)
  {
    Node ans;
    // 单个值 x 经过这次操作后的新值、途中最高值、是否被压低。
    auto change = [&](int x) -> Point
    {
      int y = max(x, v);
      if (op == '+') y = x + v;
      if (op == '<') y = min(x, v);
      return {y, max(x, y), op == '<' && x > v};
    };
    // 节点 p 管 [L,R]，要处理的是 [l,r]。
    auto go = [&](auto self, int p, int L, int R) -> void
    {
      auto& t = tr[p];
      if (op != '=' && !t.count) return;
      // 没有点会变，直接返回。
      if ((op == '<' && t.mx <= v) || (op == '>' && t.mn >= v)) return;
      // cut 为真：限制碰到了次大或次小值，一个标记说不清，要往下走。
      bool cut = (op == '<' && v <= t.second_max) || (op == '>' && v >= t.second_min);
      // 单点查询要走到底，才能取到这个点自己的压低次数。
      if (op != '=' && l <= L && R <= r && l != r && (!cut || t.mx == t.mn))
      {
        if (op == '?') merge(ans, ans, t);
        else apply(t, change);
        return;
      }
      // 到了小块：查询只看范围内的点，把它们并进答案。
      // 修改时整块的点都看一遍，顺便兑现旧标记，重算出 block。
      if (R - L < B)
      {
        Node block;
        int from = op == '?' ? max(l, L) : L, to = op == '?' ? min(r, R) : R;
        for (int i = from; i <= to; ++i)
        {
          auto [x, h, c] = leaf[i];
          bool hit = l <= i && i <= r;
          if (op == '=' && hit)
          {
            x = h = a ? a[i] : v;
            c = 0;
          }
          else
          {
            // 值比历史最大值还大，说明这个位置没放数。
            if (x > h) continue;
            auto shift = [&](Point s)
            {
              x = s.x;
              h = max(h, s.h);
              c += s.c;
            };
            // 先补上块里没兑现的标记，再做这次操作。
            if (t.high_peak != -inf) shift(t(x));
            if (op != '?' && op != '=' && hit) shift(change(x));
          }
          if (op != '?') leaf[i] = {x, h, c};
          auto& target = op == '?' ? ans : block;
          merge(target, target, {x, x, x, h, 1});
          if (op == '?' && l == r) ans.caps = c;
        }
        if (op != '?') t = block;
        return;
      }
      int m = (L + R) / 2;
      // 把标记传给两个孩子，再清空。
      auto &lc = tr[p * 2], &rc = tr[p * 2 + 1];
      if (t.high_peak != -inf)
      {
        apply(lc, t);
        apply(rc, t);
        t.high_peak = t.low_peak = t.mid_peak = -inf;
        // 查询时后面不会再合并，所以这里就要更新 old_second。
        t.caps = 0;
        t.old_second = t.second_max;
      }
      if (l <= m) self(self, p * 2, L, m);
      if (m < r) self(self, p * 2 + 1, m + 1, R);
      if (op != '?') merge(t, lc, rc);
    };
    if (n) go(go, 1, 1, n);
    return ans;
  }
  explicit SegmentBeats(int n) : n(n), tr(2 * bit_ceil(u64(n + B - 1) / B)), leaf(n + 1)
  {
  }
  explicit SegmentBeats(const vector<int>& a) : SegmentBeats(ssize(a) - 1)
  {
    walk<'='>(1, n, 0, a.data());
  }
  void insert(int i, int v) { walk<'='>(i, i, v); }
  void add(int l, int r, int v) { walk<'+'>(l, r, v); }
  void chmin(int l, int r, int v) { walk<'<'>(l, r, v); }
  void chmax(int l, int r, int v) { walk<'>'>(l, r, v); }
  Node query(int l, int r) { return walk<'?'>(l, r); }
  int cap_count(int i) { return query(i, i).caps; }
};
} // namespace fast
#endif
