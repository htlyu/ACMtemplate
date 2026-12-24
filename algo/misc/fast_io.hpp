#ifndef ACM_MISC_FAST_IO
#define ACM_MISC_FAST_IO
struct FastIo {
    static constexpr int capacity = 1LL << 16;
    FILE *in, *out;
    unsigned char input[capacity];
    char output[capacity];
    int pos = 0, len = 0, used = 0;
    explicit FastIo(FILE* in = stdin, FILE* out = stdout) : in(in), out(out) {}
    // 不可复制未刷新的输出缓冲。
    FastIo(FastIo&&) = delete;
    ~FastIo() { flush(); }
    int get() {
        if (pos == len) pos = 0, len = fread(input, 1, capacity, in);
        return pos == len ? EOF : input[pos++];
    }
    bool read(int& x) {
        int c = get();
        while (c != EOF && c <= ' ') c = get();
        bool neg = c == '-';
        if (neg || c == '+') c = get();
        u64 v = c - '0';
        // 最多多读到 9223372036854775809，仍在无符号范围。
        if (v < 10)
            while ((u64)((c = get()) - '0') < 10 && v <= LLONG_MAX / 10)
                v = v * 10 + c - '0';
        if (c > ' ' || v > u64(LLONG_MAX) + neg) {
            while (c > ' ') c = get();
            return false;
        }
        x = neg ? -v : v;
        return true;
    }
    bool flush() {
        if (!used) return true;
        size_t n = exchange(used, 0LL);
        return fwrite(output, 1, n, out) == n && fflush(out) == 0;
    }
    bool write(int x, char end = '\n') {
        if (used + 21 > capacity && !flush()) return false;
        used = to_chars(output + used, output + capacity - 1, x).ptr - output;
        if (end) output[used++] = end;
        return true;
    }
};
#endif
