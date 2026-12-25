#include "tests/test.hpp"
#include "algo/data_structure/kd_tree.hpp"

// 每个询问都检查所有点，作为标准答案。
template <int D> void kd_tree_case(mt19937_64& rng)
{
  int n = rnd(rng, 0, 2) ? rnd(rng, 0, 20) : rnd(rng, 0, 500);
  // 坐标范围很小时有大量重合，极大时检查距离平方不溢出。
  int c = array<int, 4>{0, 3, 30, D == 2 ? 1000000000 : 800000000}[rnd(rng, 0, 3)];
  // 有时让某一维全相同，点都排在一条线或一个平面上。
  int flat = rnd(rng, -2, D - 1);
  auto coordinate = [&](int d) { return d == flat ? c / 2 : rnd(rng, -c, c); };
  vector<array<int, D + 1>> p(n);
  for (auto& x : p)
  {
    for (int d = 0; d < D; ++d) x[d] = coordinate(d);
    x[D] = rnd(rng, -1000000000, 1000000000);
  }
  record_case(n, c, p);
  KdTree<D> t(p);
  for (int op = 0; op < 20; ++op)
  {
    if (n && rnd(rng, 0, 1))
    {
      int i = rnd(rng, 0, n - 1), w = rnd(rng, -1000, 1000);
      t.add(i, w);
      p[i][D] += w;
    }
    array<int, 2 * D> box;
    for (int d = 0; d < D; ++d)
    {
      // 一半的边界正好压在某个点上，另一半随便放，可能碰不到任何点。
      for (int j : {d, d + D})
        box[j] = n && rnd(rng, 0, 1) ? p[rnd(rng, 0, n - 1)][d] : rnd(rng, -c, c);
      if (box[d] > box[d + D]) swap(box[d], box[d + D]);
    }
    int s = 0;
    for (auto& x : p)
    {
      bool in = true;
      for (int d = 0; d < D; ++d) in &= box[d] <= x[d] && x[d] <= box[d + D];
      if (in) s += x[D];
    }
    CHECK(t.sum(box) == s);

    array<int, D> q;
    for (int d = 0; d < D; ++d) q[d] = rnd(rng, -c, c);
    if (n && rnd(rng, 0, 1)) copy_n(p[rnd(rng, 0, n - 1)].begin(), D, q.begin());
    vector<pair<int, int>> want(n);
    for (int i = 0; i < n; ++i)
    {
      want[i].second = i;
      for (int d = 0; d < D; ++d) want[i].first += (p[i][d] - q[d]) * (p[i][d] - q[d]);
    }
    sort(want.begin(), want.end());
    int k = rnd(rng, 1, rnd(rng, 0, 1) ? 3 : n + 2);
    want.resize(min(n, k));
    CHECK(t.nearest(q, k) == want);
  }
}

void test()
{
  // 没有点时，和为 0，最近点列表为空。
  KdTree<2> none({});
  CHECK(none.sum({-5, -5, 5, 5}) == 0 && none.nearest({0, 0}, 1).empty());
  // 只有一个点，k 超过点数时只返回这一个。
  KdTree<2> one({{3, 4, 7}});
  CHECK(one.nearest({0, 0}, 5) == vector<pair<int, int>>{{25, 0}});
  CHECK(one.sum({3, 4, 3, 4}) == 7 && one.sum({4, 4, 9, 9}) == 0);
  // 所有点重合，距离相同时编号小的在前。
  KdTree<2> same(vector<array<int, 3>>(100, {1, 1, 2}));
  CHECK(same.nearest({1, 1}, 3) == vector<pair<int, int>>{{0, 0}, {0, 1}, {0, 2}});
  CHECK(same.sum({1, 1, 1, 1}) == 200 && same.sum({0, 0, 0, 9}) == 0);

  // 离得最远的两个角，距离平方接近 long long 上限。
  const int A = 1000000000, B = 800000000;
  KdTree<2> far({{-A, -A, 1}, {A, A, 2}});
  CHECK(far.nearest({A, A}, 2) == vector<pair<int, int>>{{0, 1}, {8 * A * A, 0}});
  CHECK(far.sum({-A, -A, A, A}) == 3 && far.sum({-A, -A, A, A - 1}) == 1);
  KdTree<3> far3({{-B, -B, -B, 1}});
  CHECK(far3.nearest({B, B, B}, 1)[0].first == 12 * B * B);

  // 200×200 的格点，点权全是 1，矩形和就是格点数，树有十几层。
  const int S = 200;
  vector<array<int, 3>> cells;
  for (int i = 0; i < S * S; ++i) cells.push_back({i % S, i / S, 1});
  KdTree<2> grid(cells);
  for (int i = 0; i < S; ++i)
  {
    int j = i * 37 % S;
    CHECK(grid.sum({i, j, S, S}) == (S - i) * (S - j));
    CHECK(grid.sum({i, -1, i, j}) == j + 1);
    CHECK(grid.nearest({i, j}, 1)[0] == pair{0LL, j * S + i});
    // 从左边界外 5 格处看，最近的是同一行的第 0 列。
    CHECK(grid.nearest({-5, j}, 1)[0] == pair{25LL, j * S});
  }

  stress("data_structure_kd_tree", kd_tree_case<2>);
  stress("data_structure_kd_tree_3d", kd_tree_case<3>);
}
