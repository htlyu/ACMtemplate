// 区间批量替换。输入 n、数组、操作数 q 及 q 个四元组 l r x y。
// 将 [l,r] 中所有 x 替换成 y，最后输出数组。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 很多棵动态开点的权值线段树，每棵存一袋可重复的数。
// 树用根的编号表示，0 是空树。函数里的 [L, R] 是当前节点管的范围。
// Persistent 为 true 时，操作后旧树仍能用。
template <bool Persistent = false> struct FrequencyForest
{
  struct Node
  {
    // 左右孩子的编号，节点很多，用 int32_t 省内存。
    int32_t ls, rs;
    // 范围内只有一种数时不往下开，直接当叶子，key 就是这个数。
    // 有孩子的节点 key 为 0。
    int key;
    // cnt 是总个数，mx 是最高出现次数。
    int cnt, mx;
  };
  // tr[0] 是空节点，全为 0，不会被修改。
  vector<Node> tr{{}};
  // sum[p] 是出现 mx 次的那些数之和，with_sum 为 false 时不存。
  // spare 存废弃的节点编号，新开节点时先用它们。
  vector<int> sum{0}, spare;
  int n;
  bool with_sum;
  explicit FrequencyForest(int n, bool with_sum = true) : n(n), with_sum(with_sum) {}
  // 换题改这里：叶子 p 存 c 个 x 时的信息。
  void apply(int p, int x, int c)
  {
    tr[p] = {0, 0, x, c, c};
    if (with_sum) sum[p] = x;
  }
  // 换题改这里：怎样由左右孩子算出 p 的信息。
  void pull(int p)
  {
    int a = tr[p].ls, b = tr[p].rs, mx = max(tr[a].mx, tr[b].mx);
    tr[p].cnt = tr[a].cnt + tr[b].cnt;
    tr[p].mx = mx;
    if (with_sum) sum[p] = (tr[a].mx == mx ? sum[a] : 0) + (tr[b].mx == mx ? sum[b] : 0);
  }
  // 返回一个可以改写的节点：能原地改就用 p，否则另取一个。
  int make(int p)
  {
    if (!Persistent && p) return p;
    if (!spare.empty())
    {
      p = spare.back();
      spare.pop_back();
      return p;
    }
    tr.push_back({});
    if (with_sum) sum.push_back(0);
    return tr.size() - 1;
  }
  // 回收节点。要保留旧树时不能回收。
  void del(int p)
  {
    if (!Persistent && p) spare.push_back(p);
  }
  // 把 p 写成叶子，存 c 个 x。减到 0 个就变成空树。
  int leaf(int p, int x, int c)
  {
    if (!c)
    {
      del(p);
      return 0;
    }
    p = make(p);
    apply(p, x, c);
    return p;
  }
  // 把 p 的孩子写成 a、b。
  int join(int p, int a, int b)
  {
    // 两边都空，或者只剩一片叶子，就不需要 p 了。
    if ((!a && !b) || (!a && tr[b].key) || (!b && tr[a].key))
    {
      del(p);
      return a + b;
    }
    p = make(p);
    tr[p].ls = a;
    tr[p].rs = b;
    tr[p].key = 0;
    pull(p);
    return p;
  }
  // p 里一共有几个数。
  int total(int p) const { return tr[p].cnt; }
  // 返回 {最高出现次数, 达到该次数的那些数之和}。
  pair<int, int> mode(int p) const { return {tr[p].mx, sum[p]}; }
  // 往 p 里加 d 个 x，返回新的根。d 是负数就是删。
  int add(int p, int x, int d = 1) { return d ? add(p, x, d, 1, n) : p; }
  int add(int p, int x, int d, int L, int R)
  {
    if (!p || tr[p].key == x) return leaf(p, x, tr[p].cnt + d);
    int m = (L + R) / 2, a = tr[p].ls, b = tr[p].rs;
    // p 是存着别的数的叶子：让它当孩子，再给上面新开一个节点。
    if (tr[p].key)
    {
      if (tr[p].key <= m) a = p;
      else b = p;
      p = 0;
    }
    if (x <= m) a = add(a, x, d, L, m);
    else b = add(b, x, d, m + 1, R);
    return join(p, a, b);
  }
  // 把 p 和 q 合成一袋，返回新的根。
  int merge(int p, int q) { return merge(p, q, 1, n); }
  int merge(int p, int q, int L, int R)
  {
    // 有一边是空的，另一边整棵拿来用。
    if (!p || !q) return p + q;
    // 有一边是叶子，等于往另一边加几个相同的数。
    if (tr[p].key) swap(p, q);
    if (tr[q].key)
    {
      del(q);
      return add(p, tr[q].key, tr[q].cnt, L, R);
    }
    int m = (L + R) / 2;
    int a = merge(tr[p].ls, tr[q].ls, L, m);
    int b = merge(tr[p].rs, tr[q].rs, m + 1, R);
    // 结果写在 p 上，q 用完回收。
    del(q);
    return join(p, a, b);
  }
  // 取出 [l, r] 内的数，返回 {留下的树, 取出的树}。
  pair<int, int> split(int p, int l, int r) { return split(p, l, r, 1, n); }
  pair<int, int> split(int p, int l, int r, int L, int R)
  {
    // 叶子只有一个数，把范围缩到这个数。
    if (tr[p].key) L = R = tr[p].key;
    // 不相交就全留下，全包含就整棵取出。
    if (!p || r < L || R < l) return {p, 0};
    if (l <= L && R <= r) return {0, p};
    int m = (L + R) / 2, ls = tr[p].ls, rs = tr[p].rs;
    auto [a, c] = split(ls, l, r, L, m);
    auto [b, d] = split(rs, l, r, m + 1, R);
    // 留下的 a、b 仍接在 p 下面，取出的 c、d 接到新节点下面。
    p = join(p, a, b);
    return {p, join(0, c, d)};
  }
  // 返回出现次数最多的数。last 为 true 取最大的，否则取最小的。
  int mode_key(int p, bool last = true) const
  {
    while (p && !tr[p].key)
    {
      int a = tr[p].ls, b = tr[p].rs;
      // 两边最高次数相同时才看 last。
      if (tr[a].mx == tr[b].mx) p = last ? b : a;
      else p = tr[a].mx > tr[b].mx ? a : b;
    }
    return tr[p].key;
  }
  // 返回 [l, r] 内的 {总个数, 最高次数, 达到该次数的最小数}。
  array<int, 3> query(int p, int l, int r) const
  {
    // q 是最高次数所在的节点，次数相同时留靠左的。
    int cnt = 0, q = 0;
    auto go = [&](auto&& self, int p, int L, int R) -> void
    {
      if (tr[p].key) L = R = tr[p].key;
      if (!p || r < L || R < l) return;
      if (l <= L && R <= r)
      {
        cnt += tr[p].cnt;
        if (tr[p].mx > tr[q].mx) q = p;
        return;
      }
      int m = (L + R) / 2;
      self(self, tr[p].ls, L, m);
      self(self, tr[p].rs, m + 1, R);
    };
    go(go, p, 1, n);
    return {cnt, tr[q].mx, mode_key(q, false)};
  }
  // 按重数从小到大找第 k 个键，k 越界返回 0。
  int kth(int p, int k) const
  {
    if (k < 1 || k > total(p)) return 0;
    while (!tr[p].key)
    {
      int c = total(tr[p].ls);
      if (k <= c) p = tr[p].ls;
      else k -= c, p = tr[p].rs;
    }
    return tr[p].key;
  }
  // 从小到大访问每个数，调用 visit(数, 出现次数)。
  void for_each(int p, auto&& visit) const
  {
    if (!p) return;
    int x = tr[p].key;
    if (x) visit(x, tr[p].cnt);
    else
    {
      for_each(tr[p].ls, visit);
      for_each(tr[p].rs, visit);
    }
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n;
  FrequencyForest<> f(n, false);
  map<int, int> root;
  for (int i = 1; i <= n; ++i)
  {
    int x;
    cin >> x;
    root[x] = f.add(root[x], i);
  }
  cin >> q;
  while (q--)
  {
    int l, r, x, y;
    cin >> l >> r >> x >> y;
    if (x == y || !root.contains(x)) continue;
    auto [rest, moved] = f.split(root[x], l, r);
    root[x] = rest;
    root[y] = f.merge(root[y], moved);
  }
  vector<int> a(n + 1);
  for (auto [v, p] : root) f.for_each(p, [&](int i, int) { a[i] = v; });
  for (int i = 1; i <= n; ++i) cout << a[i] << (i == n ? '\n' : ' ');
}
