#include "tests/test.hpp"
#include "algo/misc/timer.hpp"
#include "algo/misc/debug.hpp"
#include "algo/misc/int128.hpp"
#include "algo/misc/fast_io.hpp"
#include "algo/misc/interactive_io.hpp"
#include "algo/misc/random_data.hpp"
using V = vector<int>;
using E = vector<pair<int, int>>;
constexpr int L = LLONG_MIN, H = LLONG_MAX;
i128 wide(mt19937_64& g) {
    return i128((u128(g()) << 64) | g());
}
int number(mt19937_64& g) {
    int pool[] = {0, 1, -1, L, H, H - 1, L + 1, int64_t(g()), int64_t(g())};
    return pool[g() % size(pool)];
}
string slow(i128 x) {
    string s;
    bool neg = x < 0;
    do {
        int d = x % 10;
        s = char('0' + abs(d)) + s;
        x /= 10;
    } while (x);
    return neg ? '-' + s : s;
}
void decimal(mt19937_64& g) {
    vector<i128> values{wide(g), number(g), wide(g) % 100000};
    string trace;
    for (i128 x : values) trace += slow(x) + ' ';
    record_case(trace);
    auto check = [&](auto fn) {
        for (i128 x : values) CHECK(fn(x) == slow(x));
    };
    check(to_decimal);
}
struct Event {
    bool raw, ok;
    int value;
};
void buffered(mt19937_64& g) {
    string text;
    int n = 1 + g() % 23;
    for (int i = 0; i < n; ++i) {
        int j = g() % 5;
        while (j--) text += char(g() % 33);
        switch (g() % 8) {
            case 0:
                text += char(33 + g() % 223);
                break;
            case 1:
                text += g() % 2 ? "-" : "+";
                break;
            case 2:
                text += g() % 2 ? "9223372036854775808" : "-9223372036854775809";
                break;
            case 3:
                text += string(g() % 90, '0') + to_string(g() % 100000);
                break;
            case 4:
                text += string(2 + g() % 150, '9');
                break;
            case 5:
                text += to_string(number(g)) + "x";
                break;
            default:
                text += to_string(number(g));
        }
    }
    V bytes;
    for (unsigned char c : text) bytes.push_back(c);
    record_case(bytes);
    vector<Event> events;
    int p = 0;
    while (p < ssize(bytes)) {
        if (g() % 6 == 0) {
            events.push_back({true, true, bytes[p++]});
            continue;
        }
        while (p < ssize(bytes) && bytes[p] <= ' ') ++p;
        int start = p;
        while (p < ssize(bytes) && bytes[p] > ' ') ++p;
        string tok = text.substr(start, p - start);
        if (p < ssize(bytes)) ++p;
        char* end = nullptr;
        errno = 0;
        int x = strtoll(tok.c_str(), &end, 10);
        bool ok = !tok.empty() && end == tok.c_str() + tok.size() && errno != ERANGE;
        events.push_back({false, ok, x});
    }
    vector<pair<int, char>> output;
    string expected;
    for (int i = 0; i < n; ++i) {
        int x = number(g);
        char c = g() % 2 ? char(g()) : 0;
        output.emplace_back(x, c);
        expected += to_string(x);
        if (c) expected += c;
    }
    auto check = [&]<class T>() {
        FILE* in = fmemopen(text.data(), text.size(), "r");
        char* data = nullptr;
        size_t size = 0;
        FILE* out = open_memstream(&data, &size);
        CHECK(in && out);
        {
            T io(in, out);
            int x = 37;
            for (auto [raw, ok, value] : events) {
                if (raw)
                    CHECK(io.get() == value);
                else {
                    int before = x;
                    CHECK(io.read(x) == ok && x == (ok ? value : before));
                }
            }
            int before = x;
            CHECK(io.get() == EOF && !io.read(x) && x == before);
            for (auto [v, c] : output) CHECK(io.write(v, c));
            CHECK(io.flush() && io.flush());
            CHECK(string_view(data, size) == expected);
            CHECK(io.write(13));
        }
        fclose(in);
        fclose(out);
        CHECK(string_view(data, size) == expected + "13\n");
        free(data);
    };
    check.template operator()<FastIo>();
}
struct FlushProbe : stringbuf {
    int count = 0;
    signed sync() override {
        ++count;
        return stringbuf::sync();
    }
};
struct Hex {
    int x = 0;
    friend istream& operator>>(istream& in, Hex& h) { return in >> hex >> h.x; }
};
void lines(mt19937_64& g) {
    int x = number(g), y = number(g);
    string msg = to_string(x) + " " + to_string(y);
    string line = "\nff\n10\n" + msg + " extra\n4.5\nunknown\n" + msg;
    record_case(x, y);
    auto check = [&]<class T>() {
        istringstream input(line);
        FlushProbe buf;
        ostream output(&buf);
        T io(input, output);
        Hex hexval;
        int a = 0, b = 0;
        CHECK(!io.read_line(a) && io.read_line(hexval) && hexval.x == 255);
        CHECK(io.read_line(a) && a == 10);
        CHECK(io.read_line(a, b) && a == x && b == y);
        long double v = 0;
        CHECK(io.read_line(v) && v == 4.5L);
        CHECK(!io.read_line(a));
        CHECK(io.read_line(a, b) && a == x && b == y && !io.read_line(a));
        io.send("?", x, y);
        CHECK(buf.count == 1 && buf.str() == "? " + msg + "\n");
        io.send("!");
        CHECK(buf.count == 2 && buf.str() == "? " + msg + "\n!\n");
    };
    check.template operator()<InteractiveIo>();
}
void validate(int n, const E& e, bool connected) {
    vector<V> g(n + 1);
    set<pair<int, int>> seen;
    for (auto [u, v] : e) {
        CHECK(1 <= u && u <= n && 1 <= v && v <= n && u != v);
        CHECK(seen.insert(minmax(u, v)).second);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if (!connected) return;
    V reach(n + 1);
    reach[1] = 1;
    V todo{1};
    for (int i = 0; i < ssize(todo); ++i)
        for (int v : g[todo[i]])
            if (!reach[v]) reach[v] = 1, todo.push_back(v);
    CHECK(ssize(todo) == n);
}
void random_data(mt19937_64& g) {
    u64 seed = g();
    int n = 1 + g() % 22, m = g() % (n * (n - 1) / 2 + 1);
    bool conn = (m >= n - 1 && g() % 2);
    record_case(seed, n, m, conn);
    auto check = [&]<class T>() {
        T gen(seed), copy(seed);
        auto a = gen.sequence(n, L, H);
        CHECK(ssize(a) == n + 1 && !a[0]);
        for (int i = 1; i <= n; ++i) CHECK(copy.integer(L, H) == a[i]);
        auto edges = gen.tree(n);
        CHECK(ssize(edges) == n - 1 && edges == copy.tree(n));
        validate(n, edges, true);
        auto e = gen.graph(n, m, conn);
        CHECK(ssize(e) == m && e == copy.graph(n, m, conn));
        validate(n, e, conn);
        auto z = gen.weighted(e, L, H);
        CHECK(ssize(z) == m);
        for (int i = 0; i < m; ++i) {
            auto [x, y, w] = z[i];
            CHECK(e[i] == pair{x, y} && w == copy.integer(L, H));
        }
        CHECK(gen.rng == copy.rng);
    };
    check.template operator()<RandomData>();
}
void test() {
    static_assert(Timer::Clock::is_steady);
    Timer t;
    auto start = t.seconds();
    CHECK(t.seconds() >= start && t.expired(0) &&
          !t.expired(numeric_limits<double>::infinity()));
    t.start -= chrono::seconds(3);
    CHECK(t.expired(2));
    ostringstream buf;
    auto old = cerr.rdbuf(buf.rdbuf());
    int n = 0;
    [[maybe_unused]] int line = __LINE__ + 1;
    DBG(++n);
    cerr.rdbuf(old);
#ifdef LOCAL
    CHECK(n == 1 && buf.str() == "[" + to_string(line) + "] ++n = 1\n");
#else
    CHECK(n == 0 && buf.str().empty());
#endif
    stress("io_decimal", decimal);
    stress("io_bad_fields", buffered);
    stress("io_lines", lines);
    stress("io_generated", random_data);
}
