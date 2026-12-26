#include "tests/test.hpp"
#include "algo/string/kmp.hpp"
#include "algo/string/palindrome_tree.hpp"
#include "algo/string/prefix_function.hpp"
#include "algo/string/z_function.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/string/palindrome_tree_fast.hpp"
} // namespace fast

// 随机串：字母种类少，或由短串重复几次再改掉一个字符，容易有长匹配。
string word(mt19937_64& rng, int n)
{
  int k = array{1, 2, 3, 26}[rnd(rng, 0, 3)];
  string s(n, 'a');
  for (char& c : s) c = 'a' + rnd(rng, 0, k - 1);
  if (n && rnd(rng, 0, 1))
  {
    int p = rnd(rng, 1, n);
    for (int i = p; i < n; ++i) s[i] = s[i - p];
    if (rnd(rng, 0, 1)) s[rnd(rng, 0, n - 1)] = 'a' + rnd(rng, 0, k - 1);
  }
  return s;
}

void test()
{
  stress("fast_match",
         [](auto& rng)
         {
           string s = word(rng, rnd(rng, 0, 40)), t = word(rng, rnd(rng, 0, 8));
           if (!s.empty() && rnd(rng, 0, 1))
             t = s.substr(rnd(rng, 0, ssize(s) - 1), t.size());
           // 换成任意字节，确认没有依赖小写字母。
           if (!rnd(rng, 0, 3))
             for (string* p : {&s, &t})
               for (char& c : *p) c = c == 'a' ? char(0) : char(200 + c - 'a');
           record_case(s, t);
           vector<int> starts;
           for (int i = 0; i + ssize(t) <= ssize(s); ++i)
             if (s.compare(i, t.size(), t) == 0) starts.push_back(i);
           CHECK(kmp(s, t) == starts);
           auto pi = prefix_function(s);
           for (int i = 0; i < ssize(s); ++i)
           {
             int j = i;
             while (j && s.compare(0, j, s, i + 1 - j, j)) --j;
             CHECK(pi[i] == j);
           }
           auto naive = [](string_view a, string_view b)
           {
             vector<int> v(a.size());
             for (int i = 0; i < ssize(a); ++i)
               while (i + v[i] < ssize(a) && v[i] < ssize(b) && a[i + v[i]] == b[v[i]])
                 ++v[i];
             return v;
           };
           CHECK(naive(s, s) == z_function(s));
           CHECK(naive(s, {}) == z_function(s, {}));
           string_view head = string_view(s).substr(0, s.size() / 2);
           CHECK(naive(s, head) == z_function(s, head));
           CHECK(naive(s, t) == z_function(s, t));
           CHECK(naive(t, s) == z_function(t, s));
         });
  stress("fast_palindrome_tree",
         [](auto& rng)
         {
           string s = word(rng, rnd(rng, 0, 30));
           bool undo = rnd(rng, 0, 1);
           PalindromeTree a(s, undo);
           fast::PalindromeTree b(s, undo);
           for (int q = 0; q < 40; ++q)
           {
             record_case(a.text);
             if (rnd(rng, 0, 2))
             {
               char c = 'a' + rnd(rng, 0, rnd(rng, 0, 1) ? 1 : 25);
               CHECK(a.append(c) == b.append(c));
             }
             else CHECK(a.pop() == b.pop());
             CHECK(a.text == b.text && a.last == b.last && a.st.size() == b.st.size());
             int u = a.last, x = rnd(rng, 0, 25);
             CHECK(a.st[u].len == b.st[u].len && a.st[u].suffixes == b.st[u].suffixes);
             CHECK(a.st[u].link == b.st[u].link && a.st[u].ends == b.st[u].ends);
             CHECK(a.go(u, x) == b.go(u, x) && a.go(u % 2, x) == b.go(u % 2, x));
           }
           CHECK(a.occurrences() == b.occurrences());
         });
}
