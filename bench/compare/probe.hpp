// 公共环境和比赛代码由 tools/compare.py 注入。一个子进程只跑一组输入。
mt19937_64 rng(20261224);
struct Watch {
    using Clock = chrono::steady_clock;
    Clock::time_point zero, mid, end;
    void start() {
        assert(zero == Clock::time_point{});
        zero = Clock::now();
    }
    void split() {
        assert(zero != Clock::time_point{} && mid == Clock::time_point{});
        mid = Clock::now();
    }
    void stop() {
        assert(zero != Clock::time_point{} && end == Clock::time_point{});
        end = Clock::now();
    }
    void report() {
        if (end == Clock::time_point{}) stop();
        auto ns = [](auto d) {
            return chrono::duration_cast<chrono::nanoseconds>(d).count();
        };
        int total = ns(end - zero);
        int build = mid == Clock::time_point{} ? -1 : ns(mid - zero);
        assert(total > 0 && build <= total);
        ifstream status("/proc/self/status");
        string key;
        int peak = 0;
        while (status >> key) {
            if (key == "VmHWM:") {
                status >> peak;
                break;
            }
            status.ignore(LLONG_MAX, '\n');
        }
        assert(peak > 0);
        cerr << total << ' ' << build << ' ' << peak << ' ';
    }
} watch;

// 只对算法的可观察输出折叠校验。宽整数的高低 64 位均参与。
u64 checksum = 14695981039346656037ULL;
inline void mix_word(u64 x) {
    checksum = (checksum ^ x) * 1099511628211ULL;
}
template <class T> void consume(const T& x) {
    if constexpr (is_integral_v<T> || is_enum_v<T>) {
        mix_word(x);
        if constexpr (sizeof(T) == 16) mix_word(static_cast<u128>(x) >> 64);
    } else if constexpr (ranges::range<T>) {
        if constexpr (ranges::sized_range<T>) mix_word(size(x));
        for (const auto& y : x) consume(y);
    } else if constexpr (requires { x.has_value(); }) {
        mix_word(x.has_value());
        if (x) consume(*x);
    } else {
        apply([](const auto&... y) { (consume(y), ...); }, x);
    }
}
