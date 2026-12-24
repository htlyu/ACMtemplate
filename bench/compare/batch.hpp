// 同一输入完整重放多次。只累加每次指定的计时段，保留所有返回值的校验。
void run(int mode) {
    using Duration = Watch::Clock::duration;
    Duration total{}, setup{};
    bool split = false;
    for (int i = 0; i < repeats[mode]; ++i) {
        watch = {};
        rng.seed(20261224);
        one_input(mode);
        if (watch.end == Watch::Clock::time_point{}) watch.stop();
        total += watch.end - watch.zero;
        bool has = watch.mid != Watch::Clock::time_point{};
        if (i) assert(has == split);
        if ((split = has)) setup += watch.mid - watch.zero;
    }
    watch.end = watch.zero + total;
    if (split) watch.mid = watch.zero + setup;
}
