#include "tests/test.hpp"
#include "algo/string/lyndon.hpp"

void test()
{
  CHECK(lyndon_min_suffix("").empty() && lyndon_factors("").empty());
  CHECK(lyndon_min_suffix("a") == vector<int>{0} &&
        lyndon_factors("a") == vector<int>{0});
  // 全相同：每个字符自成一段。
  CHECK(lyndon_factors("aaaa") == vector<int>{0, 1, 2, 3});
  CHECK(lyndon_min_suffix("aaaa") == vector<int>{0, 1, 2, 3});
  // 递增：整串一段。递减：每个字符一段。
  CHECK(lyndon_factors("abcd") == vector<int>{0});
  CHECK(lyndon_factors("dcba") == vector<int>{0, 1, 2, 3});
  CHECK(lyndon_factors("babaabaab") == vector<int>{0, 1, 3, 6});
  CHECK(lyndon_min_suffix("babaabaab") == vector<int>{0, 1, 1, 3, 4, 3, 6, 7, 6});
  // 末尾的半截块要重新切。
  CHECK(lyndon_factors("abaabaa") == vector<int>{0, 2, 5, 6});

  // 长串：全相同，以及每次写成 w w c、c 越来越小（半截块反复重扫）。
  int n = 1000000;
  auto same = lyndon_min_suffix(string(n, 'a'));
  for (int i = 0; i < n; ++i) CHECK(same[i] == i);
  string w = "z";
  for (char c = 'y'; ssize(w) < 2000; --c) w += w + c;
  auto p = lyndon_min_suffix(w);
  string_view v = w;
  for (int r = 1; r <= ssize(w); r += 13)
  {
    int best = 0;
    for (int i = 1; i < r; ++i)
      if (v.substr(i, r - i) < v.substr(best, r - best)) best = i;
    CHECK(p[r - 1] == best);
  }

  stress("string_lyndon",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 40), k = rnd(rng, 1, 4), per = rnd(rng, 1, 40);
           string s;
           // 混入负的 char，检查是否按无符号比较。
           for (int i = 0; i < n; ++i)
             s += i >= per && rnd(rng, 0, 9) ? s[i - per] : "ab\xf0z"[rnd(rng, 0, k - 1)];
           record_case(s);
           auto p = lyndon_min_suffix(s);
           CHECK(ssize(p) == n);
           for (int r = 1; r <= n; ++r)
           {
             string t = s.substr(0, r);
             int best = 0;
             for (int i = 1; i < r; ++i)
               if (t.substr(i) < t.substr(best)) best = i;
             CHECK(p[r - 1] == best);
           }
           // 分解唯一：每段小于自己的真后缀，且各段不增。
           auto f = lyndon_factors(s);
           CHECK(f.empty() == !n && (!n || f[0] == 0));
           f.push_back(n);
           string last;
           for (int i = 0; i + 1 < ssize(f); ++i)
           {
             CHECK(f[i] < f[i + 1]);
             string w = s.substr(f[i], f[i + 1] - f[i]);
             for (int j = 1; j < ssize(w); ++j) CHECK(w < w.substr(j));
             CHECK(!i || last >= w);
             last = w;
           }
         });
}
