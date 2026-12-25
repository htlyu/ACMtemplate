#include "tests/test.hpp"
#include "algo/misc/date_weekday.hpp"

void test()
{
  CHECK(date_to_day(1, 1, 1) == 1 && date_weekday(1, 1, 1) == 1);
  CHECK(date_to_day(1970, 1, 1) == 719163 && date_weekday(1970, 1, 1) == 4);
  CHECK(date_weekday(2000, 2, 29) == 2 && date_weekday(2024, 10, 1) == 2);
  auto leap = [](int y) { return y % 400 == 0 || (y % 4 == 0 && y % 100); };
  auto length = [&](int y, int m)
  {
    if (m == 2) return 28LL + leap(y);
    return m == 4 || m == 6 || m == 9 || m == 11 ? 30LL : 31LL;
  };
  // 从第一天起一天一天往后数，覆盖两轮多的四百年。
  int y = 1, m = 1, d = 1;
  for (int n = 1; y <= 1000; ++n)
  {
    CHECK(date_to_day(y, m, d) == n);
    CHECK(day_to_date(n) == array<int, 3>{y, m, d});
    CHECK(date_weekday(y, m, d) == n % 7);
    if (++d > length(y, m)) d = 1, ++m;
    if (m > 12) m = 1, ++y;
  }
  stress("misc_date_weekday",
         [&](mt19937_64& rng)
         {
           // 逐年逐月累加，和公式比。多取整百年和二月底附近。
           int y = rnd(rng, 1, 10000), m = rnd(rng, 1, 12);
           if (rnd(rng, 0, 2) == 0) y = rnd(rng, 1, 100) * 100;
           if (rnd(rng, 0, 1)) m = rnd(rng, 2, 3);
           int d = rnd(rng, 0, 2) ? rnd(rng, 1, length(y, m)) : length(y, m);
           record_case(y, m, d);
           int n = d;
           for (int i = 1; i < y; ++i) n += 365 + leap(i);
           for (int i = 1; i < m; ++i) n += length(y, i);
           CHECK(date_to_day(y, m, d) == n);
           CHECK(day_to_date(n) == array<int, 3>{y, m, d});
           CHECK(date_weekday(y, m, d) == n % 7);
           // 每 400 年是 146097 天，年份很大时也对。
           int k = rnd(rng, 0, 1'000'000'000);
           CHECK(date_to_day(y + 400 * k, m, d) == n + 146097 * k);
           CHECK(day_to_date(n + 146097 * k) == array<int, 3>{y + 400 * k, m, d});
         });
}
