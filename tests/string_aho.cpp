#include "tests/test.hpp"
#include "algo/string/trie.hpp"
#include "algo/string/dynamic_aho.hpp"

void test() {
    Trie t;
    int first = t.insert("za", 3);
    CHECK(t.insert("za", -3) == first && t.count("za") == 0);
    CHECK(t.find("z") > 0 && t.find("zz") == -1);
    for (int i = 0; i < 26; ++i) t.insert(string("z") + char('a' + i), i - 10);
    CHECK(t.find("za") == first);
    CHECK(t.tr[t.find("z")].pass == 65);
    t.insert("", -65);
    CHECK(t.tr[0].pass == 0 && t.count("") == -65);
    for (int i = 0; i < 26; ++i) CHECK(t.count(string("z") + char('a' + i)) == i - 10);
    AhoCorasick ac({"aa", "a", "", "ab", "b"});
    CHECK(ac.occurrences("aab") == vector<int>({1, 2, 4, 1, 1}));
    CHECK(ac.total("aa") == 6 && ac.total("aab") == 9);
    vector<string> p{"aa", "aa", "a"};
    vector<int> w{1, LLONG_MIN, LLONG_MAX};
    CHECK(AhoCorasick(p, w).total("aa") == LLONG_MAX);
    DynamicAho d;
    for (int i = 0; i < 3; ++i) d.add(p[i], w[i]);
    CHECK(d.total("aa") == LLONG_MAX);
    d.add("aa", -1);
    CHECK(d.total("aa") == LLONG_MAX - 1);
    {
        // 节点只有 1025 个，按所有字符预留稠密表会申请近 2 GiB。
        vector<string> p(16384, string(1024, 'a'));
        AhoCorasick same(p);
        CHECK(same.tr.size() == 1025 && same.total(p[0]) == ssize(p));
        CHECK(same.occurrences("z") == vector<int>(p.size()));
    }
    stress("aho_weighted_extremes", [](mt19937_64& rng) {
        const vector<string> words{"", "a", "aa", "b", "ab", "ba", "aaa", "bbbb"};
        const vector<int> vals{LLONG_MIN, LLONG_MAX, LLONG_MIN / 2, LLONG_MAX / 2, -1,
                               0,         1};
        vector<string> p;
        vector<int> w;
        DynamicAho d;
        for (int i = 0; i < 10; ++i) {
            string s = words[rng() % words.size()];
            p.push_back(words[rng() % words.size()]);
            w.push_back(vals[rng() % vals.size()]);
            record_case(p.back(), w.back(), s);
            d.add(p.back(), w.back());
            i128 sum = 0;
            for (int j = 0; j <= i; ++j)
                for (size_t k = 0; k + p[j].size() <= s.size(); ++k)
                    if (s.compare(k, p[j].size(), p[j]) == 0) sum += w[j];
            if (LLONG_MIN <= sum && sum <= LLONG_MAX) {
                CHECK(AhoCorasick(p, w).total(s) == sum);
                CHECK(d.total(s) == sum);
            }
        }
    });
}
