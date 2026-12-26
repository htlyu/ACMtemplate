#include "tests/test.hpp"
#include "algo/data_structure/lazy_segment_tree.hpp"
#include "algo/data_structure/segment_tree_merge.hpp"
#include "algo/data_structure/persistent_segment_tree.hpp"
#include "algo/data_structure/sequence_treap.hpp"
#include "algo/data_structure/historical_sum.hpp"
#include "algo/data_structure/subarray_minimum_sums.hpp"

namespace fast
{
#include "algo/data_structure/sequence_treap_fast.hpp"
}

// Info() 是空段，直接写 Info s 则不会初始化成员。
struct Tag
{
  int v;
  void apply(Tag x) { v += x.v; }
};
struct Info
{
  int n, sum;
  void apply(Tag x) { sum += x.v * n; }
  void join(Info b) { n += b.n, sum += b.sum; }
  Info operator+(Info b) const { return {n + b.n, sum + b.sum}; }
};

void test()
{
  vector<Info> a{{}, {1, 1}, {1, 2}};
  auto ok = [](Info x) { return x.sum >= 1; };
  LazySegmentTree<Info, Tag> t(a);
  CHECK(t.query(1, 2).sum == 3);
  CHECK(t.find_first(1, ok) == 1);
  CHECK(t.find_last(2, ok) == 2);
  SegTreeMerge<Info> f;
  int p = f.add(0, 1, a[1]);
  p = f.add(p, 2, a[2]);
  CHECK(f.find(p, ok) == 1);

  constexpr int M = 1000000000;
  // 十次加权和超过 long long，仍在 i128 内。
  vector<int> b(11, M);
  i128 ans = (i128)14914341925 * M;
  SequenceTreap<10, i128> s(b, 0, 1);
  fast::SequenceTreap<10, i128> u(b, 0, 1);
  CHECK(s.weighted_sum(1, 10, 10) == ans);
  CHECK(u.weighted_sum(1, 10, 10) == ans);

  // 覆盖同一个值，根的和始终只有 2×10^9。
  PersistentSegmentTree<int32_t> pst(2);
  int q = pst.build({0, M, M});
  q = pst.update(q, 1, M, true);
  CHECK(pst.query(q, 1, 2) == 2 * M);

  // 采样时全是 0，标记下传时两个大乘积正好抵消。
  HistoricalSum hist(4);
  hist.add(1, 2, -M);
  hist.add(3, 4, -M);
  hist.add(1, 4, M);
  for (int i = 0; i < 5; ++i) hist.sample(1, 4, M);
  CHECK(hist.query(1, 1) == pair<int, int>{0, 0});

  // 左右子树的历史和各自很大，合起来是 0。
  HistoricalSum halves(32);
  halves.add(1, 16, M);
  halves.add(17, 32, -M);
  halves.sample(1, 32, M);
  halves.add(1, 1, 1);
  CHECK(halves.query(1, 1).second == M * M);
  CHECK(halves.query(1, 32).second == 0);

  // 不经过中点的子数组贡献 M，经过的贡献 -M。
  int h = 100000;
  vector<int> v(2 * h + 2, M);
  v[h + 1] = -M;
  CHECK(subarray_minimum_sums(v, {{1, 2 * h + 1}})[0] == -(h + 1) * M);
}
