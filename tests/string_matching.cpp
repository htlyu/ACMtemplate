#include "tests/test.hpp"
#include "algo/string/trie.hpp"
#include "algo/string/aho_corasick.hpp"
#include "algo/string/bitset_matcher.hpp"
#include "algo/string/border_series.hpp"
#include "algo/string/dynamic_aho.hpp"
#include "algo/string/prefix_function.hpp"
#include "algo/string/kmp.hpp"
#include "algo/string/kmp_automaton.hpp"
#include "algo/string/manacher.hpp"
#include "algo/string/string_hash.hpp"
#include "algo/string/wide_hash.hpp"
#include "algo/string/z_function.hpp"

string word(mt19937_64& rng, int n, int sigma = 3) {
    string s(n, 'a');
    for (char& c : s) c += rnd(rng, 0, sigma - 1);
    return s;
}

vector<int> occurrences(string_view text, string_view pattern) {
    vector<int> pos;
    for (int i = 0; i + pattern.size() <= text.size(); ++i)
        if (text.substr(i, pattern.size()) == pattern) pos.push_back(i);
    return pos;
}

int common(string_view a, string_view b) {
    int k = 0;
    while (k < ssize(a) && k < ssize(b) && a[k] == b[k]) ++k;
    return k;
}

vector<int> naive_prefix(string_view s) {
    vector<int> pi(s.size());
    for (int i = 0; i < ssize(s); ++i)
        for (int j = 1; j <= i; ++j)
            if (s.substr(0, j) == s.substr(i + 1 - j, j)) pi[i] = j;
    return pi;
}

void test_kmp(mt19937_64& rng) {
    string s = word(rng, rnd(rng, 0, 45)), t = word(rng, rnd(rng, 0, 12));
    record_case(s, t);
    CHECK(kmp(s, t) == occurrences(s, t));
    CHECK(prefix_function(s) == naive_prefix(s));
    auto z = z_function(s), p = z_function(s, t);
    for (int i = 0; i < ssize(s); ++i) {
        auto suffix = string_view(s).substr(i);
        CHECK(z[i] == common(s, suffix) && p[i] == common(t, suffix));
    }
}

void test_automaton(mt19937_64& rng) {
    string s = word(rng, rnd(rng, 0, 10));
    KmpAutomaton a(s);
    record_case(s);
    for (int op = 0; op < 18; ++op) {
        if (rng() % 2) {
            a.pop();
            if (!s.empty()) s.pop_back();
        } else {
            char c = 'a' + rng() % 3;
            s.push_back(c);
            a.append(c);
        }
        for (int n = 0; n <= ssize(s); ++n) {
            for (int x = 0; x < 3; ++x) {
                string v = s.substr(0, n) + static_cast<char>('a' + x);
                int best = 0;
                for (int k = 1; k <= ssize(s) && k <= ssize(v); ++k)
                    if (v.compare(v.size() - k, k, s, 0, k) == 0) best = k;
                CHECK(a.step(n, x) == best);
            }
        }
        string t = word(rng, rnd(rng, 0, 10));
        auto old = a.go;
        auto expected = naive_prefix(s + t);
        CHECK(a.query(t) == vector<int>(expected.begin() + s.size(), expected.end()));
        CHECK(ranges::equal(a.go, old, [](const auto& p, const auto& q) {
            return tie(p.a, p.b, p.c, p.back) == tie(q.a, q.b, q.c, q.back);
        }));
    }
}

void test_hash_palindrome(mt19937_64& rng) {
    int n = rnd(rng, 0, 60);
    string s = word(rng, n);
    if (n && rng() % 2) s[0] = '\0', s[n - 1] = static_cast<char>(255);
    StringHash dual(s);
    WideHash wide(s);
    Manacher pal(s);
    CHECK(ssize(pal.len) == 2 * n + 1);
    for (int c = 0; c <= 2 * n; ++c) {
        int k = c % 2;
        while (k < c && c + k < 2 * n && s[(c - k) / 2 - 1] == s[(c + k) / 2]) k += 2;
        CHECK(pal.len[c] == k);
    }
    string_view view = s;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) {
            auto part = view.substr(l, r - l);
            int m = (l + r) / 2;
            CHECK(dual.combine(dual.get(l, m), dual.get(m, r), r - m) == dual.get(l, r));
            CHECK(wide.combine(wide.get(l, m), wide.get(m, r), r - m) == wide.get(l, r));
            int x = rnd(rng, 0, n - (r - l));
            bool eq = part == view.substr(x, r - l);
            CHECK((dual.get(l, r) == dual.get(x, x + r - l)) == eq);
            CHECK((wide.get(l, r) == wide.get(x, x + r - l)) == eq);
            CHECK(pal.palindrome(l, r) == equal(part.begin(), part.end(), part.rbegin()));
        }
}

void test_trie_ac(mt19937_64& rng) {
    vector<string> patterns;
    vector<int> weight;
    Trie trie;
    map<string, int> counts;
    int n = rnd(rng, 0, 16);
    for (int i = 0; i < n; ++i) {
        string s = word(rng, rnd(rng, 0, 7));
        if (i && rng() % 3 == 0) s = patterns.back();
        trie.insert(s);
        ++counts[s];
        patterns.push_back(s);
        weight.push_back(rnd(rng, -2, 3));
    }
    AhoCorasick ac(patterns), weighted(patterns, weight);
    for (int q = 0; q < 3; ++q) {
        string text = word(rng, rnd(rng, 0, 25));
        auto got = ac.occurrences(text);
        int all = 0, sum = 0;
        for (int i = 0; i < n; ++i) {
            CHECK(trie.count(patterns[i]) == counts[patterns[i]]);
            int k = occurrences(text, patterns[i]).size();
            CHECK(got[i] == k);
            all += k;
            sum += weight[i] * k;
        }
        CHECK(trie.count(text) == counts[text]);
        CHECK(ac.total(text) == all && weighted.total(text) == sum);
    }
}

void test_dynamic_ac(mt19937_64& rng) {
    DynamicAho ac;
    vector<string> active;
    CHECK(ac.total("") == 0);
    for (int i = 0; i < 35; ++i) {
        if (active.empty() || rng() % 3) {
            active.push_back(word(rng, rnd(rng, 0, 8)));
            ac.add(active.back());
        } else {
            int j = rnd(rng, 0, ssize(active) - 1);
            ac.add(active[j], -1);
            active.erase(active.begin() + j);
        }
        string text = word(rng, rnd(rng, 0, 25));
        int ans = 0;
        for (auto& t : active) ans += occurrences(text, t).size();
        CHECK(ac.total(text) == ans);
    }
}

void test_bitset_matcher(mt19937_64& rng) {
    int n = rnd(rng, 0, 200);
    string s = word(rng, n, rnd(rng, 1, 4));
    record_case(s);
    BitsetMatcher matcher(s);
    for (int q = 0; q < 20; ++q) {
        if (n && rng() % 2) {
            int i = rnd(rng, 0, n - 1);
            s[i] = 'a' + rng() % 3;
            matcher.set(i, s[i]);
        }
        int l = rnd(rng, 0, n), r = rnd(rng, l, n);
        string t = word(rng, rnd(rng, 0, 9));
        if (rng() % 3 == 0) t = s.substr(l, r - l);
        auto pos = occurrences(s, t);
        int count = 0, k = rnd(rng, 1, 8), best = LLONG_MAX;
        for (int i = 0; i < ssize(pos); ++i) {
            count += pos[i] >= l && pos[i] + ssize(t) <= r;
            if (i + k <= ssize(pos))
                best = min(best, pos[i + k - 1] - pos[i] + static_cast<int>(t.size()));
        }
        CHECK(matcher.count(l, r, t) == count);
        CHECK(matcher.shortest(k, t) == (best == LLONG_MAX ? -1 : best));
    }
}

void test_borders(mt19937_64& rng) {
    int n = rnd(rng, 1, 80), period = rnd(rng, 1, 10);
    string s = word(rng, period);
    vector<int> b;
    BorderSeries series;
    for (int i = 0; i < n; ++i) {
        if (i >= period) s.push_back(rng() % 8 ? s[i - period] : 'a' + rng() % 3);
        b.push_back(i ? rnd(rng, -10, 10) : LLONG_MAX);
        i128 expected = 0;
        for (int j = 0; j <= i; ++j)
            if (s.compare(0, i + 1 - j, s, j, i + 1 - j) == 0) expected += b[j];
        CHECK(series.append(s[i], b[i]) == expected);
    }
}

void test() {
    BorderSeries b;
    CHECK(b.append(1, 5) == 5);
    CHECK(b.append(1, 7) == 12);
    CHECK(b.append(2, 11) == 5);
    BorderSeries seq;
    for (int i = 0; i < 100000; ++i) {
        CHECK(seq.append(LLONG_MIN, LLONG_MAX) == (i128)(i + 1) * LLONG_MAX);
    }
    CHECK(kmp("aaaa", "aa") == vector<int>({0, 1, 2}));
    CHECK(kmp("", "") == vector<int>({0}));
    CHECK(z_function("ababa") == vector<int>({5, 0, 3, 0, 1}));
    CHECK(z_function("", "x").empty());
    CHECK(Manacher("a#@!@#a").palindrome(0, 7));
    CHECK(Manacher("abba").palindrome(0, 4));
    CHECK(!Manacher("ab").palindrome(0, 2));
    CHECK(AhoCorasick({"a", "a", "aa", ""}).occurrences("aaa") ==
          vector<int>({3, 3, 2, 4}));
    for (int n : {0, 1, 63, 64, 65, 127, 128, 129}) {
        BitsetMatcher m(string(n, 'a'));
        CHECK(m.count(0, n, "") == n + 1);
        CHECK(m.count(0, n, "a") == n);
        CHECK(m.count(0, n, "aa") == max(0LL, n - 1));
        CHECK(m.shortest(n, "a") == n);
    }
    {
        int n = 200003, m = 4097;
        BitsetMatcher same(string(n, 'a'));
        string t(m, 'a');
        for (int l : {0, 1, 63, 64, 65})
            CHECK(same.count(l, n - l, t) == n - l - l - m + 1);
        same.set(65536, 'b');
        same.set(65536, 'b');
        CHECK(same.count(0, n, t) == n - 2 * m + 1);
        CHECK(same.shortest(n - 2 * m + 1, t) == n);
        CHECK(same.shortest(LLONG_MAX, "") == -1);
        t[3072] = 'b';
        CHECK(same.count(63, n, t) == 1);
        CHECK(same.shortest(1, t) == m);
    }
    stress("kmp_z", test_kmp);
    stress("kmp_automaton", test_automaton);
    stress("string_hash_manacher", test_hash_palindrome);
    stress("trie_aho", test_trie_ac);
    stress("dynamic_aho", test_dynamic_ac);
    stress("bitset_matcher", test_bitset_matcher);
    stress("border_series", test_borders);
}
