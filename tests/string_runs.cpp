#include "tests/test.hpp"
#include "algo/string/runs.hpp"

// 按定义求：从小到大枚举 p，找出每段满足 s[i] = s[i+p] 的极长区间。
// 同一个区间只在 p 最小时记一次。
vector<array<int, 3>> brute_runs(const string& s)
{
  int n = s.size();
  set<pair<int, int>> seen;
  vector<array<int, 3>> res;
  for (int p = 1; 2 * p <= n; ++p)
    for (int l = 0, r; l + p < n; l = r + 1)
    {
      r = l;
      while (r + p < n && s[r] == s[r + p]) ++r;
      if (r - l >= p && seen.insert({l, r + p}).second) res.push_back({p, l, r + p});
    }
  return res;
}

void test()
{
  auto sorted = [](string_view s)
  {
    auto res = string_runs(s);
    ranges::sort(res);
    return res;
  };
  using Res = vector<array<int, 3>>;
  CHECK(sorted("").empty() && sorted("a").empty() && sorted("abc").empty());
  CHECK(sorted("aa") == Res{{1, 0, 2}});
  CHECK(sorted("aaaaa") == Res{{1, 0, 5}});
  CHECK(sorted("ababa") == Res{{2, 0, 5}});
  CHECK(sorted("aabaab") == Res{{1, 0, 2}, {1, 3, 5}, {3, 0, 6}});

  // 所有很短的 01 串。
  for (int n = 0; n <= 10; ++n)
    for (int m = 0; m < 1 << n; ++m)
    {
      string s;
      for (int i = 0; i < n; ++i) s += char('a' + (m >> i & 1));
      CHECK(sorted(s) == brute_runs(s));
    }

  // 长串：高度数组上的询问会跨过很多块，短串测不到。
  auto big = [&](string s)
  {
    s.resize(1500);
    CHECK(sorted(s) == brute_runs(s));
  };
  big(string(1500, 'a'));
  big(string(700, 'a') + 'b' + string(800, 'a'));
  string fib = "ab", last = "a", twice = "z";
  while (ssize(fib) < 1500) last = exchange(fib, fib + last);
  big(fib);
  // 每次写成 w w c，c 越来越小，各种长度的周期都有。
  for (char c = 'y'; ssize(twice) < 1500; --c) twice += twice + c;
  big(twice);

  stress("string_runs",
         [&](mt19937_64& rng)
         {
           // 偶尔出一个长串。
           int cap = rnd(rng, 0, 19) ? 60 : 400;
           int n = rnd(rng, 0, cap), k = rnd(rng, 1, 4), per = rnd(rng, 1, cap / 2);
           string s;
           // 大多照抄前一个周期，才容易出现长的 run。
           for (int i = 0; i < n; ++i)
             s +=
                 i >= per && rnd(rng, 0, 14) ? s[i - per] : "ab\xf0z"[rnd(rng, 0, k - 1)];
           record_case(s);
           auto res = sorted(s);
           CHECK(res == brute_runs(s));
           CHECK(!n || ssize(res) < n);
           // 用 run 数形如 AA 的子串，和逐个检查的结果比。
           int got = 0, want = 0;
           for (auto [p, l, r] : res)
             for (int len = 2 * p; len <= r - l; len += 2 * p) got += r - l - len + 1;
           for (int i = 0; i < n; ++i)
             for (int len = 1; i + 2 * len <= n; ++len)
               want += s.substr(i, len) == s.substr(i + len, len);
           CHECK(got == want);
         });
}
