#include "tests/test.hpp"
#include "algo/string/aho_corasick.hpp"
#include "algo/string/generalized_sam.hpp"
#include "algo/string/persistent_trie.hpp"
#include "algo/string/suffix_automaton.hpp"
#include "algo/string/trie.hpp"
#include "algo/string/xor_trie.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/string/aho_corasick_fast.hpp"
#include "algo/string/generalized_sam_fast.hpp"
#include "algo/string/persistent_trie_fast.hpp"
#include "algo/string/suffix_automaton_fast.hpp"
#include "algo/string/trie_fast.hpp"
#include "algo/string/xor_trie_fast.hpp"
} // namespace fast

// 字母种类少时容易共用前缀，26 种时容易分叉。
string word(mt19937_64& rng, int n, int k)
{
  string s(n, 'a');
  for (char& c : s) c = k == 2 ? "az"[rnd(rng, 0, 1)] : 'a' + rnd(rng, 0, k - 1);
  return s;
}

// 一批词，含空串、重复的词，以及由旧词改一截得到的词。
vector<string> dictionary(mt19937_64& rng, int k)
{
  vector<string> w;
  int n = rnd(rng, 0, 12);
  for (int i = 0; i < n; ++i)
  {
    string s = word(rng, rnd(rng, 0, 8), k);
    if (i && rnd(rng, 0, 2) == 0)
    {
      s = w[rnd(rng, 0, i - 1)];
      s.resize(rnd(rng, 0, ssize(s)));
      s += word(rng, rnd(rng, 0, 3), k);
    }
    w.push_back(s);
  }
  return w;
}

int weight(mt19937_64& rng)
{
  return rnd(rng, 0, 1) ? rnd(rng, -1000000000, 1000000000) : rnd(rng, -2, 2);
}

// 状态编号可以不同时用这个：逐个子串走一遍，比较次数和所在状态的长度。
void same_sam(const auto& a, const auto& b, const vector<string>& w, const string& t)
{
  CHECK(a.distinct() == b.distinct() && a.st.size() == b.st.size());
  auto x = a.occurrences(), y = b.occurrences();
  for (auto& s : w)
    for (int i = 0; i < ssize(s); ++i)
      for (int j = i, p = 0, q = 0; j < ssize(s); ++j)
      {
        p = a.go(p, a.symbol(s[j]));
        q = b.go(q, b.symbol(s[j]));
        CHECK(p && q && x[p] == y[q]);
        CHECK(a.st[p].len == b.st[q].len && a.st[p].ends == b.st[q].ends);
        CHECK(a.st[a.st[p].link].len == b.st[b.st[q].link].len);
      }
  auto f = a.matches(t), g = b.matches(t);
  CHECK(f.size() == g.size());
  for (int i = 0; i < ssize(f); ++i)
    CHECK(f[i][1] == g[i][1] && x[f[i][0]] == y[g[i][0]]);
}

// 按相同顺序 extend 时，连状态编号都应一样。
void equal_sam(const auto& a, const auto& b, const vector<int>& chars)
{
  CHECK(a.distinct() == b.distinct() && a.st.size() == b.st.size());
  CHECK(a.occurrences() == b.occurrences());
  for (int u = 0; u < ssize(a.st); ++u)
  {
    auto& p = a.st[u];
    auto& q = b.st[u];
    CHECK(p.len == q.len && p.link == q.link && p.ends == q.ends);
    for (int x : chars) CHECK(a.go(u, x) == b.go(u, x));
  }
}

void test()
{
  stress("fast_aho_trie",
         [](auto& rng)
         {
           int k = array{1, 2, 3, 26}[rnd(rng, 0, 3)];
           auto w = dictionary(rng, k);
           string s = word(rng, rnd(rng, 0, 30), k);
           for (auto& t : w)
             if (rnd(rng, 0, 1)) s += t;
           vector<int> c;
           for (int i = 0; i < ssize(w); ++i) c.push_back(weight(rng));
           record_case(w, c, s);
           {
             int first = rnd(rng, 0, ssize(w));
             AhoCorasick a(w), b(w, c, first);
             fast::AhoCorasick x(w), y(w, c, first);
             CHECK(a.tr.size() == x.tr.size() && b.tr.size() == y.tr.size());
             CHECK(a.occurrences(s) == x.occurrences(s) && a.total(s) == x.total(s));
             CHECK(b.occurrences(s) == y.occurrences(s) && b.total(s) == y.total(s));
             for (int i = 0; i < ssize(w); ++i)
             {
               int u = a.ends[i], v = x.ends[i];
               CHECK(a.tr[u].score == x.tr[v].score);
               CHECK(a.tr[a.fail[u]].score == x.tr[x.fail[v]].score);
             }
           }
           Trie a;
           fast::Trie b;
           for (int i = 0; i < ssize(w); ++i)
           {
             if (rnd(rng, 0, 1)) CHECK(a.insert(w[i]) == b.insert(w[i]));
             else CHECK(a.insert(w[i], c[i]) == b.insert(w[i], c[i]));
           }
           CHECK(a.tr.size() == b.tr.size());
           for (int u = 0; u < ssize(a.tr); ++u)
           {
             CHECK(a.tr[u].pass == b.tr[u].pass && a.tr[u].terminal == b.tr[u].terminal);
             for (char x = 'a'; x <= 'z'; ++x) CHECK(a.step(u, x) == b.step(u, x));
           }
           w.push_back(word(rng, rnd(rng, 0, 5), k));
           for (auto& t : w) CHECK(a.find(t) == b.find(t) && a.count(t) == b.count(t));
           w.pop_back();
           same_sam(generalized_sam(a), fast::generalized_sam(b), w, s);
         });
  stress("fast_suffix_automaton",
         [](auto& rng)
         {
           int k = array{1, 2, 3, 26}[rnd(rng, 0, 3)];
           auto w = dictionary(rng, k);
           string s = word(rng, rnd(rng, 0, 40), k), t = word(rng, 20, k);
           record_case(w, s, t);
           SuffixAutomaton a(s);
           fast::SuffixAutomaton b(s);
           SparseSam c(s);
           fast::SparseSam d(s);
           vector<int> all(26);
           iota(all.begin(), all.end(), 0);
           for (auto& x : w)
           {
             CHECK(a.insert(x) == b.insert(x) && c.insert(x) == d.insert(x));
             // 从随便一个旧状态接字符，次数也随便加。
             int p = rnd(rng, 0, ssize(a.st) - 1), y = rnd(rng, 0, k - 1),
                 z = weight(rng);
             CHECK(a.extend(p, y, z) == b.extend(p, y, z));
           }
           equal_sam(a, b, all);
           CHECK(a.matches(t) == b.matches(t) && c.matches(t) == d.matches(t));
           for (int& x : all) x += 'a';
           equal_sam(c, d, all);
           // 稀疏版直接用整数当字符。
           vector<int> v{-1000000000, 1000000000, 0, 5};
           SparseSam e;
           fast::SparseSam f;
           for (int i = 0, p = 0, q = 0; i < 25; ++i)
           {
             int x = v[rnd(rng, 0, 3)];
             p = e.extend(p, x);
             q = f.extend(q, x);
             CHECK(p == q);
           }
           equal_sam(e, f, v);
         });
  stress("fast_xor_trie",
         [](auto& rng)
         {
           int bits = array{1, 3, 7, 30, 63, 64}[rnd(rng, 0, 5)];
           XorTrie a(bits);
           fast::XorTrie b(bits);
           vector<u64> v{0, ~0ULL};
           record_case(bits);
           CHECK(!b.max_xor(0) && !b.add(0, -1) && !b.minimax() && !b.count(0));
           for (int q = 0; q < 60; ++q)
           {
             // 有一半的数取自旧数，偶尔只改一位，也偶尔带上多余的高位。
             u64 x = v[rnd(rng, 0, ssize(v) - 1)];
             if (rnd(rng, 0, 1)) x = rng() >> (64 - bits);
             else if (rnd(rng, 0, 1)) x ^= 1ULL << rnd(rng, 0, bits - 1);
             if (!rnd(rng, 0, 9)) x = rng();
             v.push_back(x);
             int d = rnd(rng, 0, 1) ? 1 : -1;
             record_case(x, d);
             CHECK(a.add(x, d) == b.add(x, d));
             CHECK(a.count(x) == b.count(x) && a.minimax() == b.minimax());
             x = rnd(rng, 0, 1) ? rng() : v[rnd(rng, 0, ssize(v) - 1)];
             CHECK(a.count(x) == b.count(x) && a.max_xor(x) == b.max_xor(x));
           }
           // 全部删光，再插一个，检查空闲节点能正常复用。
           for (u64 x : v)
             while (a.add(x, -1)) CHECK(b.add(x, -1));
           CHECK(!b.max_xor(0) && !b.minimax() && !b.add(v.back(), -1));
           CHECK(a.add(5) == b.add(5) && a.max_xor(0) == b.max_xor(0));
         });
  stress("fast_persistent_trie",
         [](auto& rng)
         {
           int bits = array{1, 3, 7, 30, 63, 64}[rnd(rng, 0, 5)], n = rnd(rng, 0, 50);
           PersistentTrie a(bits);
           fast::PersistentTrie b(bits, rnd(rng, 0, 1) ? n : 0);
           vector<u64> v{0, ~0ULL};
           record_case(bits, n);
           auto pick = [&]
           {
             u64 x = v[rnd(rng, 0, ssize(v) - 1)];
             if (rnd(rng, 0, 2) == 0) x = rng();
             else if (rnd(rng, 0, 1)) x ^= 1ULL << rnd(rng, 0, bits - 1);
             return x;
           };
           for (int i = 0; i < n; ++i)
           {
             v.push_back(rnd(rng, 0, 4) ? pick() : v.back());
             record_case(v.back());
             a.append(v.back());
             b.append(v.back());
           }
           CHECK(!b.max_xor(1, 0, 0) && !b.count(1, 0, 0));
           for (int q = 0; n && q < 50; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             u64 x = pick();
             record_case(l, r, x);
             CHECK(a.count(l, r, x) == b.count(l, r, x));
             CHECK(a.max_xor(l, r, x) == b.max_xor(l, r, x));
           }
         });
  // 有结构的较大数据：成串的公共前缀、每一位都分叉的数。
  stress("fast_f12_shaped",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 14), kind = rnd(rng, 0, 3);
           vector<string> w;
           vector<int> c;
           for (int i = 0; i <= n; ++i)
           {
             string s(i, 'a');
             if (kind == 1) s = string(n - i, 'x') + 'a' + string(i, 'x');
             if (kind == 2) s = string(n, 'a') + string(i, 'b') + 'c' + string(i, 'b');
             // 在主链的每个点上都挂一片叶子，叶子排在主链之前或之后。
             char leaf = rnd(rng, 0, 1) ? 'a' : 'z';
             if (kind == 3) w.push_back(string(i, 'm') + leaf + string(n - i, 'm'));
             else w.push_back(s);
             if (kind && rnd(rng, 0, 1))
               for (int j = 0; j < ssize(s); ++j) w.push_back(s.substr(0, j) + leaf);
           }
           shuffle(w.begin(), w.end(), rng);
           for (int i = 0; i < ssize(w); ++i) c.push_back(weight(rng));
           string t;
           for (int i = 0; i < 6; ++i) t += w[rnd(rng, 0, ssize(w) - 1)];
           record_case(w, c, t);
           AhoCorasick a(w, c);
           fast::AhoCorasick x(w, c);
           CHECK(a.tr.size() == x.tr.size() && a.total(t) == x.total(t));
           CHECK(a.occurrences(t) == x.occurrences(t));
           // 优化版的编号按层排，fail 总是更小。
           for (int u = 1; u < ssize(x.tr); ++u) CHECK(x.fail[u] < u);
           Trie b;
           fast::Trie y;
           for (int i = 0; i < ssize(w); ++i)
             CHECK(b.insert(w[i], c[i]) == y.insert(w[i], c[i]));
           auto p = generalized_sam(b);
           auto q = fast::generalized_sam(y);
           if (ssize(w) > 20) w.resize(20);
           same_sam(p, q, w, t);
           // 建好以后还能接着加词。
           p.insert(t), q.insert(t);
           w.assign(1, t.substr(0, 30));
           same_sam(p, q, w, t);
         });
  stress("fast_f12_bits",
         [](auto& rng)
         {
           int bits = array{30, 63, 64}[rnd(rng, 0, 2)];
           u64 mask = ~0ULL >> (64 - bits), base = rnd(rng, 0, 1) ? rng() & mask : 0;
           // 这些数各在一位上与 base 不同，查找路径恰好有 bits 个分叉。
           vector<u64> v{base};
           for (int i = 0; i < bits; ++i) v.push_back(base ^ 1ULL << i);
           shuffle(v.begin(), v.end(), rng);
           record_case(bits, v);
           XorTrie a(bits);
           fast::XorTrie b(bits);
           PersistentTrie c(bits);
           fast::PersistentTrie d(bits);
           for (u64 x : v)
           {
             CHECK(a.add(x) == b.add(x) && a.minimax() == b.minimax());
             CHECK(a.max_xor(~x) == b.max_xor(~x) && a.max_xor(x) == b.max_xor(x));
             c.append(x), d.append(x);
           }
           int n = v.size(), size = b.tr.size();
           CHECK(size == 2 * n);
           for (u64 x : v)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             CHECK(c.max_xor(l, r, x) == d.max_xor(l, r, x));
             CHECK(c.max_xor(l, r, ~x) == d.max_xor(l, r, ~x));
             CHECK(c.count(l, r, x) == d.count(l, r, x));
           }
           shuffle(v.begin(), v.end(), rng);
           for (u64 x : v)
           {
             CHECK(a.add(x, -1) == b.add(x, -1) && a.minimax() == b.minimax());
             CHECK(a.count(x) == b.count(x) && a.max_xor(base) == b.max_xor(base));
           }
           // 重新加回来只用旧节点，数组不再变长。
           for (u64 x : v) CHECK(a.add(x) == b.add(x) && a.minimax() == b.minimax());
           CHECK(ssize(b.tr) == size);
         });
}
