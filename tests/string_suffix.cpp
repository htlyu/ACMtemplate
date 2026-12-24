#include "tests/test.hpp"
#include "algo/string/suffix_array.hpp"
#include "algo/string/kasai.hpp"
#include "algo/string/suffix_info.hpp"
#include "algo/string/min_rotation.hpp"
#include "algo/string/sais.hpp"
#include "algo/string/suffix_lcp.hpp"

vector<int> naive_order(string_view s) {
    vector<int> order(s.size());
    iota(order.begin(), order.end(), 0LL);
    sort(order.begin(), order.end(),
         [&](int i, int j) { return s.substr(i) < s.substr(j); });
    return order;
}

int naive_lcp(string_view s, int i, int j) {
    int k = 0;
    while (i + k < ssize(s) && j + k < ssize(s) && s[i + k] == s[j + k]) ++k;
    return k;
}

int naive_rotation(const string& s) {
    int best = 0;
    string t = s + s;
    for (int i = 1; i < ssize(s); ++i)
        if (t.compare(i, s.size(), t, best, s.size()) < 0) best = i;
    return best;
}

void test_suffix(mt19937_64& rng) {
    int n = rnd(rng, 0, 170), sigma = rnd(rng, 1, 8);
    if (sigma > 6) sigma = 256;
    string s(n, 0);
    ostringstream trace;
    for (char& c : s) {
        c = static_cast<char>(rnd(rng, 0, sigma - 1));
        trace << static_cast<int>(static_cast<unsigned char>(c)) << ' ';
    }
    record_case(n, trace.str());
    auto want = naive_order(s);
    CHECK(min_rotation(s) == naive_rotation(s));
    SuffixLcp index(s);
    SuffixArray a(s);
    vector<int> rank(n + 13, -1);
    CHECK(kasai(s, rank, suffix_array(s)) == a.height);
    CHECK(rank == a.rank && ranges::equal(index.rank, a.rank) && index.rmq.a == a.height);
    SuffixArray induced(s, sais(s));
    CHECK(a.sa == want && induced.sa == want);
    CHECK(a.rank == induced.rank && a.height == induced.height);
    for (int i = 0; i < n; ++i) {
        CHECK(a.rank[a.sa[i]] == i);
        CHECK(a.height[i] == (i ? naive_lcp(s, want[i - 1], want[i]) : 0));
    }
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= n; ++j) CHECK(index.lcp(i, j) == naive_lcp(s, i, j));
    for (int q = 0; q < 30; ++q) {
        int i = rnd(rng, 0, n), j = rnd(rng, 0, n);
        int l = rnd(rng, i, n), r = rnd(rng, j, n);
        int c = s.compare(i, l - i, s, j, r - j);
        CHECK(index.compare(i, l, j, r) == (c > 0) - (c < 0));
    }
    if (n <= 25) {
        set<string> all;
        for (int i = 0; i < n; ++i)
            for (int k = 1; i + k <= n; ++k) all.insert(s.substr(i, k));
        CHECK(a.distinct() == ssize(all));
    }
}

// 独立线性证书。首字节相等时必须由右移一位的排名区分，空尾最小。
void certify_order(string_view s, const vector<int>& order) {
    int n = s.size();
    CHECK(ssize(order) == n);
    vector<int> r(n + 1, -1);
    for (int i = 0; i < n; ++i) {
        int p = order[i];
        CHECK(0 <= p && p < n && r[p] == -1);
        r[p] = i;
    }
    auto key = [&](int i) { return pair{(unsigned char)s[i], r[i + 1]}; };
    for (int i = 1; i < n; ++i) CHECK(key(order[i - 1]) < key(order[i]));
}

void test() {
    CHECK(sais("babab") == vector<int>({3, 1, 4, 2, 0}));
    // 错误分桶、h 写入时机、错误平局顺序与只看 LMS 是否重名的反例。
    for (string s : {"", "aa", "aaab", "aaba", "aababaaba", "baabab", "babac", "babacaba",
                     "bababc"}) {
        auto want = naive_order(s);
        CHECK(suffix_array(s) == want && sais(s) == want);
        SuffixLcp q(s);
        for (int i = 0; i <= ssize(s); ++i)
            for (int j = 0; j <= ssize(s); ++j)
                for (int a = i; a <= ssize(s); ++a)
                    for (int b = j; b <= ssize(s); ++b) {
                        int cmp = s.compare(i, a - i, s, j, b - j);
                        CHECK(q.compare(i, a, j, b) == (cmp > 0) - (cmp < 0));
                    }
    }
    for (int n = 0, pow = 1; n <= 8; ++n, pow *= 3) {
        for (int mask = 0; mask < pow; ++mask) {
            string s(n, 0);
            for (int i = 0, x = mask; i < n; ++i, x /= 3) s[i] = "\0\x80\xff"[x % 3];
            auto want = naive_order(s);
            CHECK(suffix_array(s) == want && sais(s) == want);
            vector<int> r;
            auto h = kasai(s, r, want);
            for (int i = 0; i < n; ++i) {
                CHECK(r[want[i]] == i);
                CHECK(h[i] == (i ? naive_lcp(s, want[i - 1], want[i]) : 0));
            }
        }
    }
    for (int n = 0; n <= 11; ++n) {
        for (int mask = 0; mask < (1LL << n); ++mask) {
            string s(n, 'a');
            for (int j = 0; j < n; ++j)
                if (mask >> j & 1) s[j] = 'b';
            auto want = naive_order(s);
            CHECK(SuffixArray(s).sa == want);
            CHECK(sais(s) == want);
            CHECK(min_rotation(s) == naive_rotation(s));
        }
    }
    string bytes;
    for (int i = 255; i >= 0; --i) bytes.push_back(static_cast<char>(i));
    CHECK(sais(bytes) == naive_order(bytes) && SuffixArray(bytes).sa == sais(bytes));

    int n = (1LL << 16) + 1;
    string same(n, 'x');
    {
        string bytes{"\xff\0a", 3};
        SuffixLcp copy(bytes);
        bytes.clear();
        CHECK(copy.compare(0, 1, 1, 3) == 1 && copy.compare(2, 2, 3, 3) == 0);
        CHECK(copy.lcp(0, 3) == 0 && copy.lcp(3, 3) == 0);
    }
    SuffixLcp lcp(same);
    SuffixArray full(same);
    CHECK(full.sa == sais(same));
    CHECK(lcp.lcp(0, 1) == n - 1 && full.distinct() == n);
    CHECK(ranges::equal(lcp.rank, full.rank) && lcp.rmq.a == full.height);
    mt19937_64 g(20261224);
    for (int type = 0; type < 6; ++type) {
        string s(200003, 0);
        if (type == 1) s.back() = 1;
        if (type == 2 || type == 3)
            for (int i = 0; i < ssize(s); ++i) s[i] = "ababaac"[i % (type == 2 ? 2 : 7)];
        if (type >= 4)
            for (char& c : s) c = g() % (type == 4 ? 4 : 256);
        auto order = suffix_array(s);
        certify_order(s, order);
        CHECK(sais(s) == order);
        SuffixArray info(s, order);
        SuffixLcp index(s);
        CHECK(ranges::equal(info.rank, index.rank) && info.height == index.rmq.a);
        CHECK(index.lcp(0, 1) == naive_lcp(s, 0, 1));
    }
    stress("suffix_array_sais_lcp_rotation", test_suffix);
}
