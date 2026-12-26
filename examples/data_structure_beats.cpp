// 区间最值操作（洛谷 P6242）。输入 n,q、数组和 q 次 op l r [v]。
// 1 加 v，2 逐项取 min，3 查询区间和，4 查询最大值，5 查询历史最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
const int inf = 4e18;

// 吉司机线段树：区间加、取小、取大，并记历史最大值和被压低次数。
struct SegmentBeats
{
  // 一组数的懒标记：add 是一共加了多少，peak 是途中最多加到过多少。
  struct Tag
  {
    int add = 0, peak = 0;
    bool empty() const { return !add && !peak; }
    // 已有这个标记，后面又来一个 x。
    void apply(const Tag& x)
    {
      peak = max(peak, add + x.peak);
      add += x.add;
    }
  };
  // 一个区间。count 是有数的位置数，空位置不算。
  struct Node
  {
    int sum = 0, count = 0, history = -inf;
    // 最大值、严格小于它的次大值、最大值的个数。
    int mx = -inf, second_max = -inf, high_count = 0;
    // 最小值、严格大于它的次小值、最小值的个数。
    int mn = inf, second_min = inf, low_count = 0;
    // 三组数各一个标记：等于最大值的，等于最小值的，其余的。
    Tag hi, lo, mid;
    // 最大值那组被压低的次数，也是标记。在叶子上就是答案。
    int caps = 0;
  };
  int n;
  vector<Node> tr;

  // 换题改这里：左右两段怎么拼成一段。
  static Node merge(const Node& a, const Node& b)
  {
    Node t;
    t.sum = a.sum + b.sum;
    t.count = a.count + b.count;
    t.history = max(a.history, b.history);
    t.mx = max(a.mx, b.mx);
    t.mn = min(a.mn, b.mn);
    for (auto c : {&a, &b})
    {
      // 这一边的最大值不是总最大值时，它就是次大值的候选。
      t.second_max = max(t.second_max, c->mx == t.mx ? c->second_max : c->mx);
      t.second_min = min(t.second_min, c->mn == t.mn ? c->second_min : c->mn);
      if (c->mx == t.mx) t.high_count += c->high_count;
      if (c->mn == t.mn) t.low_count += c->low_count;
    }
    return t;
  }
  // 换题改这里：三组数分别打上标记 hi、lo、mid，整段的答案怎么变。
  // 整段只有一种数时，它同时是最大和最小，要求传进来的 hi、lo 相同。
  static void apply(Node& t, const Tag& hi, const Tag& lo, const Tag& mid, int caps)
  {
    if (!t.count) return;
    t.history = max(t.history, t.mx + hi.peak);
    if (t.mx == t.mn) t.sum += hi.add * t.count;
    else
    {
      t.sum += hi.add * t.high_count + lo.add * t.low_count;
      t.sum += mid.add * (t.count - t.high_count - t.low_count);
      // 只有两种数时，次大值就是最小值，次小值就是最大值。
      t.second_max += t.second_max == t.mn ? lo.add : mid.add;
      t.second_min += t.second_min == t.mx ? hi.add : mid.add;
    }
    t.mx += hi.add;
    t.mn += lo.add;
    t.hi.apply(hi);
    t.lo.apply(lo);
    t.mid.apply(mid);
    t.caps += caps;
  }
  // 把 p 的标记传给两个孩子，再清空。
  void push(int p)
  {
    Node &t = tr[p], &a = tr[2 * p], &b = tr[2 * p + 1];
    if (!t.caps && t.hi.empty() && t.lo.empty() && t.mid.empty()) return;
    // 孩子还没改，所以这就是父亲打标记之前的最大值和最小值。
    int mx = max(a.mx, b.mx), mn = min(a.mn, b.mn);
    // 孩子里的 x 在父亲那里属于哪一组，就用哪一组的标记。
    // 返回引用（写成 &），不复制标记，更快。
    auto pick = [&](int x) -> const Tag&
    {
      if (x == mx) return t.hi;
      return x == mn ? t.lo : t.mid;
    };
    // 被压低的只有最大值那组，所以次数只传给含有最大值的孩子。
    for (auto c : {&a, &b})
      apply(*c, pick(c->mx), pick(c->mn), t.mid, c->mx == mx ? t.caps : 0);
    t.hi = t.lo = t.mid = Tag();
    t.caps = 0;
  }

  // 只有一个数 v 的区间。Node 加了新成员，这里也要填。
  static Node leaf(int v)
  {
    Node t;
    t.sum = t.history = t.mx = t.mn = v;
    t.count = t.high_count = t.low_count = 1;
    return t;
  }
  // 下面的递归函数里，节点 p 管 [L,R]，要处理的是 [l,r]。
  void build(int p, int L, int R, const vector<int>& a)
  {
    if (L == R)
    {
      tr[p] = leaf(a[L]);
      return;
    }
    int m = (L + R) / 2;
    build(2 * p, L, m, a);
    build(2 * p + 1, m + 1, R, a);
    tr[p] = merge(tr[2 * p], tr[2 * p + 1]);
  }
  // f 处理一整段：改好了或不用改就返回 true。
  // 一个标记说不清时返回 false，继续往孩子走。到叶子一定能改好。
  void update(int p, int L, int R, int l, int r, const auto& f)
  {
    if (l <= L && R <= r && f(tr[p])) return;
    push(p);
    int m = (L + R) / 2;
    if (l <= m) update(2 * p, L, m, l, r, f);
    if (m < r) update(2 * p + 1, m + 1, R, l, r, f);
    tr[p] = merge(tr[2 * p], tr[2 * p + 1]);
  }
  Node query(int p, int L, int R, int l, int r)
  {
    if (l <= L && R <= r) return tr[p];
    push(p);
    int m = (L + R) / 2;
    if (r <= m) return query(2 * p, L, m, l, r);
    if (m < l) return query(2 * p + 1, m + 1, R, l, r);
    return merge(query(2 * p, L, m, l, r), query(2 * p + 1, m + 1, R, l, r));
  }

  explicit SegmentBeats(int n) : n(n), tr(2 * bit_ceil((u64)n)) {}
  explicit SegmentBeats(const vector<int>& a) : SegmentBeats(ssize(a) - 1)
  {
    if (n) build(1, 1, n, a);
  }
  void insert(int i, int v)
  {
    auto f = [&](Node& t)
    {
      t = leaf(v);
      return true;
    };
    update(1, 1, n, i, i, f);
  }
  void add(int l, int r, int v)
  {
    auto f = [&](Node& t)
    {
      // 三组都加 v。途中最多加到 max(v, 0)，0 是还没加的时候。
      Tag x = {v, max(v, 0LL)};
      apply(t, x, x, x, 0);
      return true;
    };
    update(1, 1, n, l, r, f);
  }
  void chmin(int l, int r, int v)
  {
    if (tr[1].mx <= v) return;
    auto f = [&](Node& t)
    {
      if (t.mx <= v) return true;
      // 次大值也要变，或会和最大值变得相等，不能只动最大值那组。
      if (t.second_max >= v) return false;
      // 最大值那组加上 v - t.mx，是负数，所以途中最多加到 0。
      // 整段只有一种数时，它也是最小值，两组都要打。
      Tag x = {v - t.mx, 0};
      apply(t, x, t.mx == t.mn ? x : Tag(), Tag(), 1);
      return true;
    };
    update(1, 1, n, l, r, f);
  }
  void chmax(int l, int r, int v)
  {
    if (tr[1].mn >= v) return;
    auto f = [&](Node& t)
    {
      if (t.mn >= v) return true;
      if (t.second_min <= v) return false;
      // 和 chmin 对称。数变大了，途中最多加到的也是 v - t.mn。
      Tag x = {v - t.mn, v - t.mn};
      apply(t, t.mx == t.mn ? x : Tag(), x, Tag(), 0);
      return true;
    };
    update(1, 1, n, l, r, f);
  }
  Node query(int l, int r) { return query(1, 1, n, l, r); }
  int cap_count(int i) { return query(i, i).caps; }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  SegmentBeats tree(a);
  while (q--)
  {
    int op, l, r, v;
    cin >> op >> l >> r;
    if (op <= 2)
    {
      cin >> v;
      if (op == 1) tree.add(l, r, v);
      else tree.chmin(l, r, v);
    }
    else
    {
      auto t = tree.query(l, r);
      if (op == 3) cout << t.sum << '\n';
      else cout << (op == 4 ? t.mx : t.history) << '\n';
    }
  }
}
