#include "tests/test.hpp"
#include "algo/data_structure/interval_map.hpp"

// 对拍：每步随机赋值（先扫或不扫）、整段加、只读，段要首尾相接且段内的值相同。
void compare_interval_map(mt19937_64& rng, int n, int q)
{
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -3, 3);
  record_case(a);
  IntervalMap<int> t(a);
  // 每次操作最多多切两刀，被赋值清掉的段总数因此有上限。
  int removed = 0;
  for (int i = 0; i < q; ++i)
  {
    int o = rnd(rng, 0, 4), l = rnd(rng, 1, n), r = rnd(rng, l, n);
    if (rnd(rng, 0, 1)) r = min(n, l + 3);
    int v = rnd(rng, -3, 3), next = l;
    record_case(o, l, r, v);
    if (o == 4)
    {
      // 不先扫描，直接赋值，切段要由 assign 自己完成。
      t.assign(l, r, v);
      fill(a.begin() + l, a.begin() + r + 1, v);
      CHECK(t.find(r) == l && t.to[l] == r && t.val[l] == v);
      continue;
    }
    t.walk(l, r,
           [&](int s, int e, int& x)
           {
             CHECK(s == next && s <= e && e <= r);
             next = e + 1;
             for (int j = s; j <= e; ++j) CHECK(a[j] == x);
             if (o == 0) x += v;
             if (o == 1) ++removed;
           });
    CHECK(next == r + 1);
    if (o == 1) t.assign(l, r, v);
    for (int j = l; j <= r; ++j)
      if (o < 2) a[j] = o ? v : a[j] + v;
    if (o == 1) CHECK(t.find(r) == l && t.to[l] == r && t.val[l] == v);
    int x = rnd(rng, 1, n), s = t.find(x);
    CHECK(s <= x && x <= t.to[s] && t.val[s] == a[x]);
  }
  CHECK(removed <= n + 2 * q);
}

void test()
{
  // 长度为 0 只要求能建。
  IntervalMap<int> empty(vector<int>{0});
  IntervalMap<string> one(vector<string>{"", "x"});
  one.assign(1, 1, "y");
  one.walk(1, 1, [](int l, int r, string& s) { CHECK(l == 1 && r == 1 && s == "y"); });

  // bitset 有四层，查找和清除都要跨很多层。
  const int n = 300000;
  IntervalMap<int> t(vector<int>(n + 1, 7));
  t.assign(1, n, 1);
  CHECK(t.find(n) == 1 && t.to[1] == n);
  t.assign(n, n, 2);
  t.assign(4096, 262144, 3);
  CHECK(t.find(4095) == 1 && t.find(262144) == 4096 && t.find(n - 1) == 262145);
  vector<array<int, 3>> got;
  t.walk(1, n, [&](int l, int r, int x) { got.push_back({l, r, x}); });
  CHECK(got == vector<array<int, 3>>{
                   {1, 4095, 1}, {4096, 262144, 3}, {262145, n - 1, 1}, {n, n, 2}});

  stress("data_structure_interval_map",
         [](mt19937_64& rng) { compare_interval_map(rng, rnd(rng, 1, 12), 40); });
  stress("data_structure_interval_map_words", [](mt19937_64& rng)
         { compare_interval_map(rng, rnd(rng, 0, 1) ? rnd(rng, 60, 130) : 300, 40); });
}
