#include "tests/test.hpp"
#include "algo/string/suffix_automaton.hpp"
#include "algo/string/generalized_sam.hpp"
#include "algo/string/sam_endpos.hpp"

string random_word(mt19937_64& rng, int max_len) {
    string s(rnd(rng, 0, max_len), 'a');
    for (char& c : s) c += rng() % 3;
    return s;
}

vector<string> dictionary(mt19937_64& rng, int n) {
    vector<string> words;
    ostringstream trace;
    for (int i = 0; i < n; ++i) {
        string s = random_word(rng, 10);
        if (i && rng() % 4 == 0) s = words.back();
        words.push_back(s);
        trace << '"' << s << "\" ";
    }
    record_case(n, trace.str());
    return words;
}

map<string, int> naive_count(const vector<string>& words) {
    map<string, int> all;
    for (auto& s : words)
        for (int i = 0; i < ssize(s); ++i)
            for (int k = 1; i + k <= ssize(s); ++k) ++all[s.substr(i, k)];
    return all;
}

void validate(const auto& sam, const map<string, int>& expected, const string& text) {
    CHECK(sam.distinct() == ssize(expected));
    auto occ = sam.occurrences();
    CHECK(occ == sam.occurrences());
    for (auto& [word, count] : expected) {
        int p = 0;
        for (char c : word) {
            p = sam.go(p, sam.symbol(c));
            CHECK(p);
        }
        CHECK(sam.st[p].len >= ssize(word));
        CHECK(sam.st[sam.st[p].link].len < ssize(word));
        CHECK(occ[p] == count);
    }
    auto match = sam.matches(text);
    for (int i = 0; i < ssize(text); ++i) {
        int start = 0;
        while (start <= i && !expected.contains(text.substr(start, i + 1 - start)))
            ++start;
        auto [p, len] = match[i];
        CHECK(len == i + 1 - start);
        if (len)
            CHECK(occ[p] == expected.at(text.substr(start, len)));
        else
            CHECK(p == 0);
    }
}

void test_sam(mt19937_64& rng) {
    auto words = dictionary(rng, rnd(rng, 0, 8));
    auto expected = naive_count(words);
    string text = random_word(rng, 23);
    SuffixAutomaton online;
    SparseSam sparse;
    Trie trie;
    for (auto& s : words) {
        online.insert(s);
        sparse.insert(s);
        trie.insert(s);
    }
    auto offline = generalized_sam(trie);
    validate(online, expected, text);
    validate(sparse, expected, text);
    validate(offline, expected, text);
    validate(SuffixAutomaton(text), naive_count({text}), text);

    vector<int> sequence;
    for (char c : text) {
        if (c == 'a')
            sequence.push_back(LLONG_MIN);
        else
            sequence.push_back(c == 'b' ? LLONG_MAX : 0);
    }
    int p = 0;
    SparseSam nums;
    for (int x : sequence) p = nums.extend(p, x);
    set<vector<int>> unique;
    for (int i = 0; i < ssize(sequence); ++i)
        for (int j = i + 1; j <= ssize(sequence); ++j)
            unique.emplace(sequence.begin() + i, sequence.begin() + j);
    CHECK(nums.distinct() == ssize(unique));
}

void test_documents(mt19937_64& rng) {
    int m = rnd(rng, 1, 8);
    auto words = dictionary(rng, m);
    string text = 'b' + random_word(rng, 15);
    int n = text.size();
    record_case(text);
    SamEndpos index(text, words);
    for (int q = 0; q < 40; ++q) {
        int i = rnd(rng, 0, n - 1), j = rnd(rng, i + 1, n);
        int l = rnd(rng, 1, m), r = rnd(rng, l, m);
        int total = 0, best = 0, id = 0;
        for (int k = l; k <= r; ++k) {
            const string& s = words[k - 1];
            int cnt = 0;
            for (int x = 0; x + j - i <= ssize(s); ++x)
                cnt += s.compare(x, j - i, text, i, j - i) == 0;
            total += cnt;
            if (cnt > best) best = cnt, id = k;
        }
        CHECK(index.query(l, r, i, j) == array<int, 3>{total, best, id});
    }
}

void test_positions(mt19937_64& rng) {
    string s = random_word(rng, 25);
    record_case(s);
    int n = s.size();
    SamEndpos index(s);
    for (int q = 0; q < 40; ++q) {
        int a = rnd(rng, 0, n), b = rnd(rng, a, n);
        int c = rnd(rng, 0, n), d = rnd(rng, c, n);
        int best = 0;
        for (int i = a; i < b; ++i) {
            int k = 0;
            while (i + k < b && c + k < d && s[i + k] == s[c + k]) ++k;
            best = max(best, k);
        }
        CHECK(index.longest_prefix(a, b, c, d) == best);
    }
}

void sam_edges() {
    SuffixAutomaton s("ab");
    int b = s.insert("b");
    CHECK(s.st[b].len == 1);
    CHECK(s.occurrences()[b] == 2);
    s.insert("abb");
    validate(s, naive_count({"ab", "b", "abb"}), "abbba");
    for (int w : {1, -1}) {
        Trie t;
        t.insert("a", LLONG_MAX);
        t.insert("c", LLONG_MIN);
        t.insert("b", w);
        auto m = generalized_sam(t);
        auto occ = m.occurrences();
        CHECK(occ[0] == w - 1);
        CHECK(occ[m.go(0, 0)] == LLONG_MAX);
        CHECK(occ[m.go(0, 2)] == LLONG_MIN);
    }
    Trie t;
    for (int i = 32; i; --i)
        t.insert(string(32 - i, 'x') + "a" + string(i, 'x') + string(32, 'c'));
    auto m = generalized_sam(t);
    int p = 0;
    for (int i = 0; i < 32; ++i) p = m.go(p, 'c' - 'a');
    CHECK(m.occurrences()[p] == 32);
}

void test() {
    sam_edges();
    // 频数过界后用两侧获胜标签恢复层号，INT32_MIN 不能直接取负。
    SamEndpos packed("");
    int limit = 1LL << 26;
    CHECK(packed.mark(limit - 1, 31) == INT32_MAX);
    int u = packed.node({{}, packed.mark(limit - 1), 1});
    int p = packed.merge(u, -(1LL << 30), ssize(packed.tr));
    CHECK(packed.cnt(p) == limit && packed.height(p) == 31 && packed.height(u) == 0);
    int v = packed.node({{}, packed.mark(INT32_MAX), 1});
    CHECK(packed.cnt(v) == INT32_MAX && packed.height(v) == 0);
    SamEndpos sharedRoot("bba", {"bba", "ba"});
    CHECK(sharedRoot.query(1, 2, 1, 3) == array<int, 3>{2, 1, 1});
    SamEndpos cap("abxxxa");
    CHECK(cap.longest_prefix(2, 4, 0, 2) == 0);
    SamEndpos fragment("abxab");
    CHECK(fragment.longest_prefix(3, 4, 0, 2) == 1);
    CHECK(fragment.query(0, 3, 0, 2) == array<int, 3>{1, 1, 2});
    SamEndpos empty("ab", vector<string>(257));
    CHECK(empty.query(1, 257, 1, 2) == array<int, 3>{0, 0, 0});
    SamEndpos signs("x", {"", "x", "", "x", ""});
    CHECK(signs.query(1, 5, 0, 1) == array<int, 3>{2, 1, 2});

    // 同一直接标签可在多个状态上出现。反复跨过 2 的幂分叉并穿插空文档。
    vector<string> many(257);
    for (int i = 1; i <= 257; ++i)
        if (i % 5) many[i - 1] = string(1 + i % 6, 'a');
    SamEndpos shared("aaaaaa", many);
    for (int len = 1; len <= 6; ++len)
        for (int l : {1, 2, 3, 7, 15, 31, 63, 127, 128, 129, 255, 256, 257}) {
            int total = 0, best = 0, id = 0;
            for (int r = l; r <= 257; ++r) {
                int hits = max<int>(0, ssize(many[r - 1]) - len + 1);
                total += hits;
                if (hits > best) best = hits, id = r;
                CHECK(shared.query(l, r, 0, len) == array<int, 3>{total, best, id});
            }
        }
    SamEndpos tail("baaaa");
    CHECK(tail.query(LLONG_MIN, LLONG_MAX, 1, 4) == array<int, 3>{2, 1, 4});
    CHECK(tail.query(LLONG_MIN, LLONG_MIN, 1, 3) == array<int, 3>{});
    CHECK(tail.query(5, 4, 1, 3) == array<int, 3>{});
    CHECK(tail.longest_prefix(4, 5, 1, 4) == 1);
    CHECK(tail.longest_prefix(0, 3, 3, 5) == 2);
    SamEndpos documents("abbba", {"", "bb", "abbb", "bbb", "bbb"});
    CHECK(documents.query(1, 5, 1, 3) == array<int, 3>{7, 2, 3});
    CHECK(documents.query(1, 5, 0, 5) == array<int, 3>{0, 0, 0});
    SamEndpos same(string(10000, 'z'));
    CHECK(same.longest_prefix(0, 10000, 1, 10000) == 9999);
    CHECK(same.query(1, 10000, 0, 2) == array<int, 3>{9999, 1, 2});
    stress("sam_dense_sparse_generalized", test_sam);
    stress("sam_document_endpos", test_documents);
    stress("sam_position_endpos", test_positions);
}
