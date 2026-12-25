#include "tests/test.hpp"
#include "algo/data_structure/historical_max.hpp"
#include "algo/data_structure/historical_sum.hpp"
#include "algo/data_structure/suffix_cover_sums.hpp"
void test()
{
  HistoricalMax h({0, -1000000000, -999999999});
  h.add(1, 2, 1000000000);
  h.add(1, 2, 1000000000);
  h.assign(1, 2, -1000000000);
  h.add(1, 2, 1);
  CHECK(h.maximum(1, 1) == -999999999);
  CHECK(h.historical_max(1, 1) == 1000000000);
  CHECK(h.historical_max(2, 2) == 1000000001);
  // 当前值加完又减回零，历史值仍是采样时留下的大负数。
  HistoricalSum two(2);
  for (int i = 0; i < 2; ++i) two.add(1, 2, -1000000000);
  for (int i = 0; i < 2; ++i) two.sample(1, 2, 1000000000);
  for (int i = 0; i < 2; ++i) two.add(1, 2, 1000000000);
  for (int i = 1; i <= 2; ++i)
  {
    auto [x, y] = two.query(i, i);
    CHECK(x == 0 && y == -4000000000000000000);
  }
  for (int n : {1, 2, 3, 4, 8, 9, 10, 80, 81, 82, 728, 729, 730, 59048, 59049, 59050})
  {
    HistoricalSum h(n);
    h.sample(1, n, 11);
    h.add(n, n, -12);
    h.sample(1, n, 5);
    h.add(1, n, 4);
    h.sample(n, n, 3);
    auto [s, t] = h.query(1, n);
    CHECK(s == 4 * n - 12 && t == -84);
    CHECK(h.query(n, n).second == -84);
  }
  HistoricalSum clock(3);
  clock.add(1, 1, 1);
  for (int i = 0; i < 3; i++) clock.sample(1, 3, 1000000000);
  CHECK(clock.query(1, 1).second == 3000000000);
  HistoricalSum s(7);
  for (int v : {1000000000, -1000000000})
  {
    s.add(1, 7, v);
    s.sample(1, 7, 1000000000);
    s.add(1, 7, -v);
  }
  s.sample(1, 7, 1000000000);
  s.add(2, 7, 1);
  s.sample(2, 3, 8);
  CHECK(s.query(1, 7).second == 16);
  CHECK(s.query(2, 2).second == 8);
  CHECK(s.query(1, 7).first == 6);
  CHECK(suffix_cover_sums({0, 1, 2, 2, 2, 2}, {{1, 5, 1, 5}}) == vector<int>{45});
  vector<int> a{0, -1000000000, 0, 1000000000, -1000000000, -1000000000};
  auto q = suffix_cover_sums(a, {{4, 5, 1, 3}, {1, 5, 5, 5}, {1, 5, 1, 5}});
  CHECK((q == vector<int>{0, 17, 38}));
}
