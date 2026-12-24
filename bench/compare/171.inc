void run(int mode) {
    int n = mode == 0 ? 420000 : mode == 1 ? 720000 : 290000;
    FILE *in = tmpfile(), *out = tmpfile();
    assert(in && out);
    vector<int> want(n, 91), a(n, 91);
    vector<char> valid(n, 1), ok(n);
    string input;
    for (int i = 0; i < n; ++i) {
        if (mode == 2 && i % 3 == 0) {
            valid[i] = 0;
            input += i % 4 == 0   ? "9223372036854775808"
                     : i % 4 == 1 ? "-9223372036854775809"
                     : i % 4 == 2 ? "9x4"
                                  : "+";
        } else {
            want[i] = mode == 0   ? int64_t(rng() % 2000001) - 1000000
                      : mode == 1 ? int64_t(rng())
                                  : int64_t(rng() % 10000000);
            if (mode == 2) input += "+0000000000000000000000000";
            input += to_string(want[i]);
        }
        input += i % 2 ? " " : "\r\n";
    }
    assert(fwrite(input.data(), 1, input.size(), in) == input.size());
    rewind(in);
    watch.start();
    {
        FastIo io(in, out);
        for (int i = 0; i < n; ++i) ok[i] = io.read(a[i]);
        int x = 0;
        assert(!io.read(x));
        watch.split();
        for (int i = 0; i < n; ++i) assert(io.write(a[i], i % 2 ? ' ' : '\n'));
        assert(io.flush());
    }
    watch.stop();
    assert(a == want && valid == ok);
    consume(a);
    consume(ok);
    rewind(out);
    char s[8192];
    while (size_t k = fread(s, 1, sizeof(s), out)) consume(string_view(s, k));
    fclose(in);
    fclose(out);
}
