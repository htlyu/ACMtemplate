#include "tests/test.hpp"
#include "algo/string/lcs_bitset.hpp"

int brute_lcs(const auto& a, const auto& b)
{
  int m = b.size();
  vector<int> f(m + 1);
  for (auto x : a)
  {
    int old = 0;
    for (int j = 1; j <= m; ++j)
    {
      int up = f[j];
      f[j] = x == b[j - 1] ? old + 1 : max(f[j], f[j - 1]);
      old = up;
    }
  }
  return f[m];
}

void test()
{
  using S = string;
  CHECK(lcs_bitset(S(), S()) == 0);
  CHECK(lcs_bitset(S(), S("a")) == 0);
  CHECK(lcs_bitset(S("a"), S()) == 0);
  CHECK(lcs_bitset(S("a"), S("a")) == 1);
  CHECK(lcs_bitset(S("a"), S("b")) == 0);
  CHECK(lcs_bitset(S("abcbdab"), S("bdcaba")) == 4);
  CHECK(lcs_bitset(vector<int>{3, 1, 5}, vector<int>{3, 5, 1}, 10) == 2);
  // 长度落在 64 和 512 的边界附近，全相同或完全没有公共字符。
  for (int n : {63, 64, 65, 256, 511, 512, 513, 1023, 1024, 1025, 1300})
    for (int m : {1, 64, 512, 600, 1300})
    {
      CHECK(lcs_bitset(S(n, 'a'), S(m, 'a')) == min(n, m));
      CHECK(lcs_bitset(S(n, 'a'), S(m, 'b')) == 0);
    }
  // 最大的取值 k-1 也能用，负责最后一行 bitset。
  CHECK(lcs_bitset(vector<int>{4, 0, 4}, vector<int>{0, 4, 4}, 5) == 2);
  // 大一些的排列：答案等于把 b 换成在 a 里的位置后的最长上升子序列。
  {
    int n = 20000;
    mt19937_64 rng(17);
    vector<int> a(n), b(n), at(n), tail;
    iota(a.begin(), a.end(), 0);
    ranges::shuffle(a, rng);
    b = a;
    // 前一半只打乱一点，后一半完全打乱。
    for (int i = 0; i + 1 < n / 2; i += 7) swap(b[i], b[i + 1]);
    shuffle(b.begin() + n / 2, b.end(), rng);
    for (int i = 0; i < n; ++i) at[a[i]] = i;
    for (int x : b)
    {
      auto it = ranges::lower_bound(tail, at[x]);
      if (it == tail.end()) tail.push_back(at[x]);
      else *it = at[x];
    }
    CHECK(lcs_bitset(a, b, n) == ssize(tail));
    CHECK(lcs_bitset(b, a, n) == ssize(tail));
  }
  stress("string_lcs_bitset",
         [](mt19937_64& rng)
         {
           int k = rnd(rng, 0, 3) ? rnd(rng, 1, 5) : rnd(rng, 100, 1000);
           int big = rnd(rng, 0, 2) ? 60 : 1200;
           vector<int> a(rnd(rng, 0, big)), b(rnd(rng, 0, big));
           for (int& x : a) x = rng() % k;
           for (int& x : b) x = rng() % k;
           // 有时让 b 是 a 改几处得到的，答案接近全长，进位更长。
           if (!a.empty() && rnd(rng, 0, 2) == 0)
           {
             b = a;
             for (int t = rnd(rng, 0, 5); t--;) b[rng() % b.size()] = rng() % k;
             b.erase(b.begin() + rng() % b.size());
           }
           record_case(a, b);
           int want = brute_lcs(a, b);
           CHECK(lcs_bitset(a, b, k) == want);
           CHECK(lcs_bitset(b, a, k) == want);
           if (k <= 26)
           {
             string s, t;
             for (int x : a) s += 'a' + x;
             for (int x : b) t += 'a' + x;
             CHECK(lcs_bitset(s, t) == want);
           }
         });
}
