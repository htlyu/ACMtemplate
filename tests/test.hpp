#pragma once
#include "contest.hpp"

namespace testing {
inline string current_case;
inline ostringstream details;
inline vector<int> draws;
inline int groups = 0, cases = 0;

inline void trace() {
    // 崩溃或 sanitizer 中止时也能找回最后一组输入。
    static const char* file = getenv("CASE_FILE");
    if (!file) return;
    static ofstream out(file);
    out.seekp(0);
    out << current_case << '\n' << details.str() << "\n--\n" << flush;
}

[[noreturn]] inline void fail(const char* expr, const char* file, int line) {
    cerr << file << ':' << line << " CHECK(" << expr << ")\n"
         << current_case << '\n'
         << details.str() << endl;
    if (!draws.empty()) {
        cerr << "rnd:";
        for (int x : draws) cerr << ' ' << x;
        cerr << endl;
    }
    abort();
}

inline void describe(const auto& value) {
    if constexpr (requires { details << value; }) {
        details << value;
    } else if constexpr (ranges::range<decltype(value)>) {
        details << '[';
        for (const auto& x : value) {
            describe(x);
            details << ' ';
        }
        details << ']';
    } else {
        details << '(';
        apply([](const auto&... xs) { ((describe(xs), details << ' '), ...); }, value);
        details << ')';
    }
}
} // namespace testing

#define CHECK(...)                                                                       \
    do {                                                                                 \
        if (!(__VA_ARGS__)) testing::fail(#__VA_ARGS__, __FILE__, __LINE__);             \
    } while (false)

inline int rnd(mt19937_64& rng, int l, int r) {
    CHECK(l <= r);
    int x = uniform_int_distribution<int>(l, r)(rng);
    testing::draws.push_back(x);
    return x;
}

template <class... Args> void record_case(const Args&... args) {
    ((testing::describe(args), testing::details << ' '), ...);
    testing::details << '\n';
    testing::trace();
}

template <class F> void stress(string_view name, F run) {
    using namespace testing;
    if (getenv("GROUP") && name != getenv("GROUP")) return;
    const int rounds = getenv("ROUNDS") ? stoll(getenv("ROUNDS")) : 1000;
    const u64 seed = getenv("SEED") ? stoull(getenv("SEED")) : 20261224ULL;
    CHECK(rounds >= 1);
    ++groups;
    for (int i = 0; i < rounds; ++i) {
        // 每个样例独立播种，失败时用 ROUNDS=1 SEED=... 单独重放。
        current_case = "GROUP=" + string(name) + " ROUNDS=1 SEED=" + to_string(seed + i);
        details.str("");
        draws.clear();
        trace();
        mt19937_64 rng(seed + i);
        run(rng);
        ++cases;
    }
    current_case.clear();
    details.str("");
    draws.clear();
    trace();
}

void test();

signed main() {
    test();
    if (getenv("GROUP") && !testing::groups) {
        cerr << "No such test group: " << getenv("GROUP") << '\n';
        return 2;
    }
    cout << testing::groups << " groups, " << testing::cases << " random cases\n";
}
