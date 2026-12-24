#include "tests/test.hpp"
#include "algo/misc/fast_io.hpp"
#include "algo/misc/interactive_io.hpp"
#include "algo/misc/timer.hpp"
#include "algo/misc/debug.hpp"

struct Flushed : stringbuf {
    int count = 0;
    signed sync() override {
        ++count;
        return stringbuf::sync();
    }
};

struct Redirect {
    istream& other;
    friend istream& operator>>(istream&, Redirect& r) { return r.other; }
};

void test() {
    static_assert(!is_copy_constructible_v<FastIo> && !is_copy_assignable_v<FastIo>);
    {
        istringstream src("7\n"), other("42");
        ostringstream out;
        InteractiveIo io(src, out);
        Redirect r{other};
        int x = 0;
        CHECK(io.read_line(r, x) && x == 42);
    }
    Timer time;
    CHECK(!time.expired(3600) && time.expired(0));
    int evaluated = 0;
    DBG(++evaluated);
#ifdef LOCAL
    CHECK(evaluated == 1);
#else
    CHECK(!evaluated);
#endif
    auto check_read = [](const string& text, const vector<int>& expected) {
        FILE* f = tmpfile();
        CHECK(f);
        CHECK(fwrite(text.data(), 1, text.size(), f) == text.size());
        rewind(f);
        {
            FastIo io(f);
            int x = 42;
            for (int v : expected) CHECK(io.read(x) && x == v);
            CHECK(!io.read(x));
        }
        fclose(f);
    };
    check_read("  \n", {});
    check_read("   +7\t-8\r\n-0 0  -", {7, -8, 0, 0});
    check_read("-9223372036854775808 9223372036854775807", {LLONG_MIN, LLONG_MAX});
    check_read("-9223372036854775809", {});
    check_read("9223372036854775808", {});
    check_read("123x", {});
    FILE* bad = tmpfile();
    CHECK(bad);
    fputs("922337203685477580875 7 bad23 -11 12z9 +4\n", bad);
    rewind(bad);
    {
        FastIo io(bad);
        int x = 17;
        for (int expected : {7, -11, 4}) {
            int old = x;
            CHECK(!io.read(x) && x == old);
            CHECK(io.read(x) && x == expected);
        }
        CHECK(!io.read(x));
    }
    fclose(bad);
    check_read(string(65535, ' ') + "-10\n" + string(65536, ' ') + "200", {-10, 200});
    check_read(string(1, static_cast<char>(255)), {});

    FILE* f = tmpfile();
    CHECK(f);
    string expected;
    {
        FastIo io(nullptr, f);
        for (int i = 0; i < 10000; ++i) {
            int v = i & 1 ? LLONG_MIN + i : LLONG_MAX - i;
            CHECK(io.write(v));
            expected += to_string(v) + '\n';
        }
        CHECK(io.write(LLONG_MIN, 0));
        expected += to_string(LLONG_MIN);
    }
    rewind(f);
    string got(expected.size(), ' ');
    CHECK(fread(got.data(), 1, got.size(), f) == got.size());
    CHECK(got == expected && fgetc(f) == EOF);
    fclose(f);
    stress("fast_io", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 60);
        vector<int> values(n);
        string input;
        for (int& x : values) {
            x = static_cast<int>(rng());
            input += to_string(x) + (rng() & 1 ? " " : "\n");
        }
        check_read(input, values);
        FILE* f = tmpfile();
        CHECK(f);
        {
            FastIo out(nullptr, f);
            for (int x : values) CHECK(out.write(x, ' '));
            CHECK(out.flush());
        }
        rewind(f);
        for (int x : values) {
            int y;
            CHECK(fscanf(f, "%lld", &y) == 1 && x == y);
        }
        fclose(f);
    });

    stress("interactive_io", [](mt19937_64& rng) {
        int n = rnd(rng, -500, 500);
        istringstream in(to_string(n) + " 0.25\nno-number\n");
        Flushed buf;
        ostream out(&buf);
        InteractiveIo io(in, out);
        int value;
        long double d;
        CHECK(io.read_line(value, d) && value == n && d == 0.25L);
        CHECK(!io.read_line(value) && !io.read_line(value));
        io.send("?", n, n + 1);
        io.send("!", n);
        CHECK(buf.count == 2);
        CHECK(buf.str() == "? " + to_string(n) + " " + to_string(n + 1) + "\n! " +
                               to_string(n) + "\n");
    });
}
