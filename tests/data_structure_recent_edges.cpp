#include "tests/test.hpp"
#include "algo/data_structure/range_components.hpp"
#include "algo/data_structure/spanning_width.hpp"
void test()
{
  // 叶子伸展后若仍用 0 表示方向，会吞掉更高祖先迟到的镜像。
  RecentForest block(4);
  CHECK(!block.add(2, 1) && !block.add(3, 2) && !block.add(4, 3));
  CHECK(block.add(4, 1) == 1);
  int n = 83, m = 4 * n;
  vector<array<int, 2>> edges;
  RecentForest f(n);
  for (int i = 0; i < m; ++i)
  {
    int x = i % n + 1, y = (i + 1) % n + 1;
    if (i & 1) swap(x, y);
    edges.push_back({x, y});
    CHECK(f.add(x, y) == max(0LL, i - n + 2));
  }
  RangeComponents g(n, edges);
  for (int l = 1; l <= m; ++l)
    for (int r = l; r <= m; ++r) CHECK(g.count(l, r) == max(1LL, n - r + l - 1));
  RangeComponents loops(n, vector<array<int, 2>>(512, {1, 1}));
  for (int i = 1; i <= 512; ++i) CHECK(loops.count(i, 512) == n);
  // 存 64 个位置的桶不能把成员掩码写成 32 位。
  RangeComponents one(1, vector<array<int, 2>>(33, {1, 1}));
  CHECK(one.count(2, 2) == 1);
  // 重复淘汰、末行不满 64 个槽、恰好走到末行起点。
  for (int s : {63, 64, 65, 4095, 4096, 4097})
  {
    vector<array<int, 2>> a(s, {1, 2});
    a[1] = {3, 4};
    a.back() = {3, 4};
    RangeComponents t(4, a);
    CHECK(t.count(1, s) == 2 && t.count(3, s - 1) == 3);
    for (int i = 3; i < s; ++i) CHECK(t.count(i, s) == 2);
  }
  CHECK(
      minimum_spanning_width(
          3, {{1, 2, -1000000000}, {2, 3, 0}, {2, 3, 1000000000}, {3, 1, 1000000000}}) ==
      0);
  CHECK(minimum_spanning_width(0, {}) == 0);
  CHECK(!minimum_spanning_width(1000000, {}));
  CHECK(!minimum_spanning_width(2, {{1, 1, 0}, {2, 2, 0}}));
  CHECK(minimum_spanning_width(2, {{1, 1, 0}, {1, 2, -1000000000}, {1, 2, 1000000000}}) ==
        0);
  // 恰好 n-1 条边。根收缩三条权 1 的边，覆盖输入前两项后仍须清空并查集。
  CHECK(minimum_spanning_width(
            6, {{1, 2, 1}, {2, 3, 10}, {3, 4, 1}, {4, 5, 20}, {5, 6, 1}}) == 19);
  CHECK(minimum_spanning_width(3, {{2, 3, -1000000000}, {1, 2, 1000000000}}) ==
        2000000000);
  // 子区间若也原地投影，左支会把映射后的权 5 边写进右支，误得极差 1。
  CHECK(minimum_spanning_width(
            4, {{1, 2, 0}, {3, 4, 3}, {3, 1, 4}, {1, 4, 5}, {2, 3, 6}}) == 2);
  CHECK(!minimum_spanning_width(4, {{1, 2, 0}, {1, 2, 0}, {3, 4, 0}, {4, 4, 0}}));
}
