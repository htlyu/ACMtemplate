#include "tests/test.hpp"
#include "algo/string/kmp.hpp"
#include "algo/string/kmp_automaton.hpp"
#include "algo/string/min_rotation.hpp"
#include "algo/string/z_function.hpp"

void test() {
    for (string s : {"alfa", "aaba", "aaaba", "0010", "baba", "babacaba"}) {
        int best = 0;
        for (int i = 1; i < ssize(s); ++i)
            if (s.substr(i) + s.substr(0, i) < s.substr(best) + s.substr(0, best))
                best = i;
        CHECK(min_rotation(s) == best);
    }
    string bytes("\0\xff\0\xff\0", 5);
    CHECK(kmp(bytes, bytes.substr(0, 3)) == vector<int>({0, 2}));
    CHECK(kmp(bytes, "") == vector<int>({0, 1, 2, 3, 4, 5}));
    CHECK(z_function(bytes, bytes.substr(0, 3)) == vector<int>({3, 0, 3, 0, 1}));
    CHECK(z_function("abc", "") == vector<int>(3));
    // 匹配恰好用完暂存的模式前缀，借来的 Z 值即使越过右端也要再比。
    CHECK(z_function("aaaa", "aa") == vector<int>({2, 2, 2, 1}));
    CHECK(z_function("aaaa", "aab") == vector<int>({2, 2, 2, 1}));
    CHECK(z_function("aaaaab", "aaab") == vector<int>({3, 3, 4, 2, 1, 0}));
    CHECK(z_function("aaaaaba", "aaaaa") == vector<int>({5, 4, 3, 2, 1, 0, 1}));
    CHECK(z_function("abababab", "abab") == vector<int>({4, 0, 4, 0, 4, 0, 2, 0}));
    string s(100003, 'a'), p(100002, 'a');
    s.back() = p.back() = 'b';
    auto z = z_function(s, p);
    CHECK(z[0] == 100001 && z[1] == 100002);
    for (int i = 2; i < ssize(s); ++i) CHECK(z[i] == ssize(s) - i - 1);
    // 每段的第一个 a 只匹配一位，第二个却能匹配到文本末尾。
    {
        string x = "ab";
        for (int i = 0; i < 66667; ++i) x += "aab";
        int n = ssize(x);
        for (int m : {n, n - 13}) {
            auto z = m == n ? z_function(x) : z_function(x, string_view(x).substr(0, m));
            for (int i = 0; i < n; ++i)
                CHECK(z[i] == (i % 3 == 0 ? min(m, n - i) : i % 3 == 2));
        }
    }
    KmpAutomaton a;
    CHECK(a.query("aaa") == vector<int>({0, 1, 2}));
    CHECK(a.append('a') == 0);
    CHECK(a.query("aaba") == vector<int>({1, 2, 0, 1}));
    CHECK(a.step(0, 0) == 1 && a.step(1, 0) == 1);
    a.pop();
    CHECK(a.step(0, 0) == 0);
    {
        int n = 200003;
        KmpAutomaton long_word(string(n, 'z'));
        auto pi = long_word.query(string(n + 1, 'z') + 'a');
        CHECK(pi.front() == n && pi[n] == n + n && pi.back() == 0);
        CHECK(long_word.append('a') == 0);
        long_word.pop();
        CHECK(long_word.append('z') == n);
    }
    stress("binary_match", [](mt19937_64& rng) {
        string s(rnd(rng, 0, 60), 0), p(rnd(rng, 0, 40), 0);
        for (auto* t : {&s, &p})
            for (char& c : *t) c = "\x00\x80\xff"[rng() % 3];
        auto z = z_function(s, p);
        auto pi = prefix_function(s);
        for (int i = 0; i < ssize(s); ++i) {
            int k = i;
            while (k && s.compare(0, k, s, i - k + 1, k)) --k;
            CHECK(pi[i] == k);
        }
        int at_min = 0;
        for (int i = 1; i < ssize(s); ++i)
            if (s.substr(i) + s.substr(0, i) < s.substr(at_min) + s.substr(0, at_min))
                at_min = i;
        CHECK(min_rotation(s) == at_min);
        vector<int> at;
        for (size_t i = 0; i <= s.size(); ++i) {
            if (s.compare(i, p.size(), p) == 0) at.push_back(i);
            if (i < s.size()) {
                int k = 0;
                while (i + k < s.size() && k < ssize(p) && s[i + k] == p[k]) ++k;
                CHECK(k == z[i]);
            }
        }
        CHECK(kmp(s, p) == at);
    });
}
