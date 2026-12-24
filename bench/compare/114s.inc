void run(int mode) {
    int n = 2000003, h = mode == 0 ? 1 : mode == 1 ? 2 : 65;
    string s(n, 'a');
    for (int i = h; i < n; i += h + 2) s[i] = 'b';
    string_view p = string_view(s).substr(0, n - 13);
    watch.start();
#if BASELINE
    auto z = mode ? z_match(s, p) : z_function(s);
#else
    auto z = mode ? z_function(s, p) : z_function(s);
#endif
    watch.stop();
    consume(z);
}
