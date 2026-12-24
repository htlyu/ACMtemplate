#ifndef ACM_MISC_TIMER
#define ACM_MISC_TIMER
struct Timer {
    using Clock = chrono::steady_clock;
    Clock::time_point start = Clock::now();
    double seconds() const {
        return chrono::duration<double>(Clock::now() - start).count();
    }
    bool expired(double limit) const { return seconds() >= limit; }
};
#endif
