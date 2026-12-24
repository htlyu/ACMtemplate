#include "tests/test.hpp"
#include "algo/string/palindrome_tree.hpp"
#include "algo/string/double_palindrome.hpp"
#include "algo/string/palindrome_score.hpp"
#include "algo/string/palindrome_series.hpp"

bool palindrome(string_view s) {
    return equal(s.begin(), s.end(), s.rbegin());
}

map<string, int> palindromes(string_view s) {
    map<string, int> result;
    for (int i = 0; i < ssize(s); ++i)
        for (int j = 1; i + j <= ssize(s); ++j)
            if (palindrome(s.substr(i, j))) ++result[string(s.substr(i, j))];
    return result;
}

void validate(const PalindromeTree& t, const string& s) {
    CHECK(t.text == s);
    auto expected = palindromes(s);
    auto count = t.occurrences();
    CHECK(t.occurrences() == count);
    CHECK(ssize(t.st) == ssize(expected) + 2);
    int best = 0, suffixes = 0;
    for (auto& [part, total] : expected) {
        int len = part.size(), p = len % 2;
        for (int i = len / 2; i < len; ++i) {
            p = t.go(p, part[i] - 'a');
            CHECK(p >= 2);
        }
        CHECK(t.st[p].len == len && count[p] == total);
        if (s.ends_with(part)) {
            best = max(best, len);
            ++suffixes;
        }
    }
    CHECK(t.st[t.last].len == best && t.st[t.last].suffixes == suffixes);
}

void test_rollback(mt19937_64& rng) {
    PalindromeTree t("", true);
    string s;
    ostringstream ops;
    for (int i = 0; i < 35; ++i) {
        if (rng() % 5 < 2) {
            CHECK(t.pop() == !s.empty());
            if (!s.empty()) s.pop_back();
            ops << '-';
        } else {
            char c = 'a' + rng() % 3;
            t.append(c);
            s.push_back(c);
            ops << c;
        }
        validate(t, s);
    }
    record_case(ops.str());
    validate(PalindromeTree(s), s);
}

void test_score(mt19937_64& rng) {
    int n = rnd(rng, 0, 5), mod = rnd(rng, 1, 1000);
    PalindromeScore score(n, mod, 2);
    string s;
    map<string, int> counts;
    // 枚举所有目标串，逐个统计相同回文子串形成的位置对。
    for (int mask = 0; mask < (1LL << n); ++mask) {
        string word(n, 'a');
        for (int j = 0; j < n; ++j) word[j] += mask >> j & 1;
        for (auto& [key, c] : palindromes(word)) counts[key] += c;
    }
    for (int i = 0; i < 20; ++i) {
        if (rng() % 3) {
            s.push_back('a' + rng() % 2);
            score.append(s.back());
        } else {
            CHECK(score.pop() == !s.empty());
            if (!s.empty()) s.pop_back();
        }
        int want = 0;
        for (auto& [key, c] : palindromes(s)) want += c * counts[key];
        CHECK(score.total == want % mod);
    }
}

void test_partitions(const string& s, int mod) {
    int n = s.size(), best = 0;
    vector<int> dp(n + 1);
    dp[0] = 1 % mod;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            auto part = string_view(s).substr(j, i - j);
            if (!palindrome(part)) continue;
            if ((i - j) % 2 == 0) dp[i] = (static_cast<i128>(dp[i]) + dp[j]) % mod;
            int half = (i - j) / 2;
            if ((i - j) % 4 == 0 && part.substr(0, half) == part.substr(half))
                best = max(best, i - j);
        }
    }
    CHECK(longest_double_palindrome(s) == best);
    CHECK(even_palindrome_partitions(s, mod) == dp[n]);
}

void test() {
    {
        PalindromeScore t(LLONG_MAX, LLONG_MAX, 1);
        t.append('a');
        CHECK(t.total == 0);
        t.append('a');
        CHECK(t.total == LLONG_MAX - 1);
        t.append('a');
        CHECK(t.total == LLONG_MAX - 4);
        CHECK(t.pop() && t.total == LLONG_MAX - 1);
        CHECK(t.pop() && t.total == 0);
        CHECK(t.pop() && !t.pop() && t.total == 0);
    }
    {
        PalindromeTree t("abacaba", true);
        for (int i = 0; i < 520; ++i) {
            char c = 'a' + i % 26;
            t.append(c);
            validate(t, string("abacaba") + c);
            CHECK(t.pop());
            validate(t, "abacaba");
        }
    }

    for (int n = 0; n <= 9; ++n)
        for (int mask = 0; mask < (1LL << n); ++mask) {
            string s(n, 'a');
            for (int j = 0; j < n; ++j) s[j] += mask >> j & 1;
            validate(PalindromeTree(s), s);
            validate(PalindromeTree(s, true), s);
            test_partitions(s, 1000000007);
        }
    test_partitions(string(200, 'a'), LLONG_MAX);
    test_partitions("", 1);
    test_partitions("aabbaaaa", LLONG_MAX - 5);
    test_partitions(string("\0\xff\xff\0", 4), 13);
    test_partitions(string("ab\0\0baab\0\0ba", 12), 12);
    CHECK(longest_double_palindrome(string(100000, 'a')) == 100000);
    {
        PalindromeTree t(string(10000, 'a'), true);
        for (int i = 0; i < 10000; ++i) {
            t.append('b');
            CHECK(t.st[t.last].len == 1);
            CHECK(t.pop());
            CHECK(t.st[t.last].len == 10000);
        }
    }
    stress("palindrome_tree_rollback", test_rollback);
    stress("palindrome_score", test_score);
    stress("palindrome_series_double", [&](mt19937_64& rng) {
        int n = rnd(rng, 0, 55), sigma = rnd(rng, 1, 4);
        string s(n, 'a');
        for (char& c : s) c += rng() % sigma;
        record_case(s);
        test_partitions(s, rnd(rng, 1, 10000));
    });
}
