#include "tests/test.hpp"
#include "algo/string/kmp.hpp"
#include "algo/string/kmp_automaton.hpp"
#include "algo/string/manacher.hpp"
#include "algo/string/palindrome_tree.hpp"
#include "algo/string/prefix_function.hpp"
#include "algo/string/z_function.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/string/kmp_automaton_fast.hpp"
#include "algo/string/kmp_fast.hpp"
#include "algo/string/manacher_fast.hpp"
#include "algo/string/palindrome_tree_fast.hpp"
#include "algo/string/prefix_function_fast.hpp"
#include "algo/string/z_function_fast.hpp"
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
           CHECK(fast::prefix_function(s) == prefix_function(s));
           CHECK(fast::kmp(s, t) == kmp(s, t));
           CHECK(fast::kmp(s, s) == kmp(s, s));
           CHECK(fast::z_function(s) == z_function(s));
           CHECK(fast::z_function(s, {}) == z_function(s, {}));
           string_view head = string_view(s).substr(0, s.size() / 2);
           CHECK(fast::z_function(s, head) == z_function(s, head));
           CHECK(fast::z_function(s, t) == z_function(s, t));
           CHECK(fast::z_function(t, s) == z_function(t, s));
           CHECK(fast::Manacher(s).len == Manacher(s).len);
         });
  stress("fast_kmp_automaton",
         [](auto& rng)
         {
           string s = word(rng, rnd(rng, 0, 20));
           KmpAutomaton a(s);
           fast::KmpAutomaton b(s);
           for (int q = 0; q < 30; ++q)
           {
             int op = rnd(rng, 0, 3);
             record_case(op, a.s);
             if (op == 0) a.pop(), b.pop();
             else if (op == 1)
             {
               char c = 'a' + rnd(rng, 0, rnd(rng, 0, 1) ? 1 : 25);
               CHECK(a.append(c) == b.append(c));
             }
             else if (op == 2)
             {
               string t = word(rng, rnd(rng, 0, 10));
               CHECK(a.query(t) == b.query(t));
             }
             else
             {
               int i = rnd(rng, 0, ssize(a.s)), x = rnd(rng, 0, 25);
               CHECK(a.go(i, x) == b.go(i, x));
             }
           }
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
