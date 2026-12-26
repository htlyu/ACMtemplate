#include "tests/test.hpp"
#include "algo/string/wildcard_match.hpp"

vector<int> brute_wildcard(const string& s, const string& p, char w)
{
  vector<int> ans;
  for (int i = 0; i + ssize(p) <= ssize(s); ++i)
  {
    bool ok = true;
    for (int j = 0; j < ssize(p); ++j)
      ok = ok && (s[i + j] == p[j] || s[i + j] == w || p[j] == w);
    if (ok) ans.push_back(i);
  }
  return ans;
}

void test()
{
  using V = vector<int>;
  CHECK(wildcard_match("", "") == V{0});
  CHECK(wildcard_match("ab", "") == V{0, 1, 2});
  CHECK(wildcard_match("", "?").empty());
  CHECK(wildcard_match("ab", "???").empty());
  CHECK(wildcard_match("a", "a") == V{0});
  CHECK(wildcard_match("a", "b").empty());
  CHECK(wildcard_match("?", "b") == V{0});
  CHECK(wildcard_match("ab?bc", "a?c") == V{0, 2});
  // 换了通配符以后，问号只是普通字符。
  CHECK(wildcard_match("a?b*", "?*", '*') == V{1});
  // 长度落在 64 和 256 的边界附近，全相同，只在末尾不同。
  for (int n : {63, 64, 65, 127, 128, 129, 255, 256, 257, 320, 513})
    for (int k : {1, 63, 64, 65, 128, 192, 193, 256, 257, 512, 513})
    {
      string s(n, 'a'), p(k, 'a');
      CHECK(ssize(wildcard_match(s, p)) == max(0LL, n - k + 1));
      CHECK(ssize(wildcard_match(s, string(k, '?'))) == max(0LL, n - k + 1));
      p.back() = 'b';
      CHECK(wildcard_match(s, p).empty());
      s.back() = 'b';
      CHECK(wildcard_match(s, p) == (k <= n ? V{n - k} : V{}));
    }
  // 只有一个候选，右移后需要回到左边相邻的块。
  {
    string s(400, 'a'), p(150, 'a');
    s[128] = p[63] = 'b';
    CHECK(wildcard_match(s, p) == V{65});
  }
  // 编号 0 和 127 的字符，以及编号最大的字符当通配符。
  {
    string s{0, 127, 'a', 0, 'b'}, p{0, 'b'};
    CHECK(wildcard_match(s, p, 127) == V{0, 3});
    CHECK(wildcard_match(s, p) == V{3});
  }
  // 大一些的数据：全 a 的文本里只有一个 b，盖住它的起点都不行。
  for (int k : {1, 4096, 50000, 99999, 100000})
    for (int at : {0, 49999, 99999})
    {
      int n = 100000;
      string s(n, 'a');
      s[at] = 'b';
      V want;
      for (int i = 0; i + k <= n; ++i)
        if (at < i || at >= i + k) want.push_back(i);
      CHECK(wildcard_match(s, string(k, 'a')) == want);
    }
  stress("string_wildcard_match",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 700), k = rnd(rng, 0, rnd(rng, 0, 3) ? n : 8);
           int sigma = rnd(rng, 1, 3), a = rnd(rng, 0, 4), b = rnd(rng, 0, 4);
           char w = rnd(rng, 0, 1) ? '?' : '*';
           string s(n, w), p(k, w);
           for (char& c : s)
             if ((int)(rng() % 4) >= a) c = 'a' + rng() % sigma;
           // 一半情况从文本里截取模式串，保证长模式也有解。
           int from = rnd(rng, 0, n - min(n, k));
           bool copy = rnd(rng, 0, 1);
           for (int j = 0; j < k; ++j)
             if ((int)(rng() % 4) >= b)
               p[j] = copy && from + j < n ? s[from + j] : 'a' + rng() % sigma;
           record_case(s, p, w);
           CHECK(wildcard_match(s, p, w) == brute_wildcard(s, p, w));
         });
}
