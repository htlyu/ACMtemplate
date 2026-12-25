#include "tests/test.hpp"
#include "algo/data_structure/segment_tree_merge.hpp"

// 众数：总个数、最高次数、达到该次数的键之和。
struct MergeMode
{
  int cnt = 0, mx = 0, sum = 0;
  void join(const MergeMode& o) { mx = cnt += o.cnt; }
  MergeMode operator+(const MergeMode& o) const
  {
    int m = max(mx, o.mx);
    return {cnt + o.cnt, m, (mx == m ? sum : 0) + (o.mx == m ? o.sum : 0)};
  }
  bool operator==(const MergeMode&) const = default;
};
// 最大子段和：左右次序不能交换，能查出拼接方向写反。
struct MergeSegment
{
  int sum = 0, pre = 0, suf = 0, best = 0;
  static MergeSegment of(int v) { return {v, max(v, 0LL), max(v, 0LL), max(v, 0LL)}; }
  void join(const MergeSegment& o) { *this = of(sum + o.sum); }
  MergeSegment operator+(const MergeSegment& o) const
  {
    return {sum + o.sum, max(pre, sum + o.pre), max(o.suf, o.sum + suf),
            max({best, o.best, suf + o.pre})};
  }
  bool operator==(const MergeSegment&) const = default;
};

// 用 map 逐键重算 [l, r] 的信息。
template <class Info> Info brute(const map<int, Info>& m, int l, int r)
{
  Info s;
  for (auto& [x, v] : m)
    if (l <= x && x <= r) s = s + v;
  return s;
}

// 若干棵树上随机加点、合并、分裂、询问，与 map 对拍。
template <class Info> void run_forest(mt19937_64& rng, auto value)
{
  const int kind = rnd(rng, 0, 3);
  auto key = [&]
  {
    if (kind == 0) return rnd(rng, 1, 1);
    if (kind == 1) return rnd(rng, -8, 8);
    if (kind == 2) return rnd(rng, -1000000000, 1000000000);
    return rnd(rng, 0, 1) ? (1LL << rnd(rng, 0, 59)) - rnd(rng, 0, 1)
                          : rnd(rng, -1000000000000000000, 1000000000000000000);
  };
  const int k = rnd(rng, 1, 5);
  SegTreeMerge<Info> t;
  vector<int> root(k);
  vector<map<int, Info>> a(k);
  int most = 0;
  for (int q = 0; q < 80; ++q)
  {
    int i = rnd(rng, 0, k - 1), j = rnd(rng, 0, k - 1), op = rnd(rng, 0, 4);
    if (op <= 1)
    {
      int x = key();
      Info v = value(rng, x);
      root[i] = t.add(root[i], x, v);
      if (a[i].contains(x)) a[i][x].join(v);
      else a[i][x] = v;
    }
    else if (op == 2 && i != j)
    {
      root[i] = t.merge(root[i], exchange(root[j], 0));
      for (auto& [x, v] : a[j])
        if (a[i].contains(x)) a[i][x].join(v);
        else a[i][x] = v;
      a[j].clear();
    }
    else if (op == 3 && i != j && !root[j])
    {
      int x = key();
      tie(root[i], root[j]) = t.split(root[i], x);
      auto it = a[i].upper_bound(x);
      a[j].insert(it, a[i].end());
      a[i].erase(it, a[i].end());
    }
    else if (op == 4)
    {
      // 取出一段键，再与剩下两头合并回去。
      int l = key(), r = key();
      if (l > r) swap(l, r);
      auto [x, high] = t.split(root[i], r);
      auto [low, mid] = t.split(x, l - 1);
      CHECK(t.all(mid) == brute(a[i], l, r));
      root[i] = t.merge(t.merge(low, high), mid);
    }
    int l = key(), r = key(), keys = 0;
    if (l > r) swap(l, r);
    CHECK(t.query(root[i], l, r) == brute(a[i], l, r));
    for (int u = 0; u < k; ++u)
    {
      CHECK(!root[u] == a[u].empty());
      CHECK(t.all(root[u]) == brute(a[u], -inf, inf));
      keys += a[u].size();
    }
    // 废节点被重复利用，总节点数只随同时存在的键数增长。
    most = max(most, keys);
    CHECK(ssize(t.t) <= 2 * most + 10);
  }
}

void test()
{
  {
    SegTreeMerge<MergeMode> t;
    CHECK(t.merge(0, 0) == 0 && t.split(0, 5) == pair(0LL, 0LL));
    CHECK(t.all(0) == MergeMode{} && t.query(0, -5, 5) == MergeMode{});
    int p = t.add(0, 7, {2, 2, 7});
    CHECK(t.split(p, 6) == pair(0LL, p) && t.split(p, 7) == pair(p, 0LL));
    p = t.add(p, -3, {1, 1, -3});
    CHECK(t.all(p) == MergeMode{3, 2, 7});
    CHECK(t.query(p, -3, -3) == MergeMode{1, 1, -3});
    // 空树和总不成立时的约定。
    auto never = [](const MergeMode&) { return false; };
    CHECK(t.find(0, never) == 0 && t.find(p, never) == 7);
  }
  {
    // 0 和正负 2 的幂：每一层都有分叉，树最深。两棵交错合并后逐个键切开。
    SegTreeMerge<MergeMode> t;
    vector<int> keys{0};
    for (int i = 0; i < 60; ++i) keys.push_back(1LL << i), keys.push_back(-(1LL << i));
    ranges::sort(keys);
    int n = keys.size(), p = 0, q = 0;
    for (int i = 0; i < n; ++i)
    {
      int& r = i % 2 ? p : q;
      r = t.add(r, keys[i], {1, 1, 0});
    }
    p = t.merge(p, q);
    CHECK(ssize(t.t) == 2 * n);
    for (int i = 0; i < n; ++i)
    {
      CHECK(t.query(p, -inf, keys[i]).cnt == i + 1);
      CHECK(t.query(p, keys[i], inf).cnt == n - i);
      CHECK(t.find(p, [&](const MergeMode& s) { return s.cnt > i; }) == keys[i]);
      auto [l, r] = t.split(p, keys[i]);
      CHECK(t.all(l).cnt == i + 1 && t.all(r).cnt == n - i - 1);
      p = t.merge(r, l);
      CHECK(ssize(t.t) == 2 * n);
    }
  }
  stress("data_structure_segment_tree_merge_mode",
         [](mt19937_64& rng)
         {
           run_forest<MergeMode>(rng,
                                 [](mt19937_64& g, int x)
                                 {
                                   int c = rnd(g, 1, 3);
                                   return MergeMode{c, c, x % 1000003};
                                 });
         });
  stress("data_structure_segment_tree_merge_segment",
         [](mt19937_64& rng)
         {
           run_forest<MergeSegment>(rng, [](mt19937_64& g, int)
                                    { return MergeSegment::of(rnd(g, -9, 9)); });
         });
  stress("data_structure_segment_tree_merge_kth",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40), w = rnd(rng, 0, 20);
           SegTreeMerge<MergeMode> t;
           int p = 0;
           vector<int> a(n);
           for (int& x : a) p = t.add(p, x = rnd(rng, -w, w), {1, 1, x});
           ranges::sort(a);
           for (int k = 1; k <= n; ++k)
             CHECK(t.find(p, [&](const MergeMode& s) { return s.cnt >= k; }) == a[k - 1]);
         });
  stress("data_structure_segment_tree_merge_subtree",
         [](mt19937_64& rng)
         {
           // 随机树、链、菊花上求子树众数之和。
           int n = rnd(rng, 1, 40), shape = rnd(rng, 0, 2), w = rnd(rng, 1, n);
           vector<int> fa(n + 1), c(n + 1), root(n + 1);
           vector<map<int, int>> m(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             if (i > 1) fa[i] = shape == 0 ? rnd(rng, 1, i - 1) : shape == 1 ? i - 1 : 1;
             c[i] = rnd(rng, 1, w);
             for (int u = i; u; u = fa[u]) ++m[u][c[i]];
           }
           SegTreeMerge<MergeMode> t;
           for (int u = n; u; --u)
           {
             root[u] = t.add(root[u], c[u], {1, 1, c[u]});
             int mx = 0, sum = 0;
             for (auto [x, k] : m[u]) mx = max(mx, k);
             for (auto [x, k] : m[u]) sum += k == mx ? x : 0;
             CHECK(t.all(root[u]).mx == mx && t.all(root[u]).sum == sum);
             root[fa[u]] = t.merge(root[fa[u]], root[u]);
           }
         });
}
